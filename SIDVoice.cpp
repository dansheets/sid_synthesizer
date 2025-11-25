#include "SIDVoice.h"

SIDVoice::SIDVoice()
{
    filter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
}

void SIDVoice::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
    oscillator.setSampleRate(sampleRate);
    ringModOscillator.setSampleRate(sampleRate);
    
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = 512;
    spec.numChannels = 1;
    filter.prepare(spec);
}

void SIDVoice::reset()
{
    oscillator.reset();
    ringModOscillator.reset();
    envState = EnvState::Idle;
    envLevel = 0.0f;
    currentNote = -1;
    lfoPhase = 0.0f;
    filter.reset();
}

void SIDVoice::setAPVTS(juce::AudioProcessorValueTreeState* apvts)
{
    apvtsPtr = apvts;
}

void SIDVoice::noteOn(int note, int vel)
{
    currentNote = note;
    velocity = vel / 127.0f;
    
    // Calculate and set frequency
    float frequency = 440.0f * std::pow(2.0f, (note - 69) / 12.0f);
    oscillator.setFrequency(frequency);
    ringModOscillator.setFrequency(frequency * 2.0f);  // One octave up
    
    // Reset LFO phase for consistent modulation
    lfoPhase = 0.0f;
    
    // Start envelope
    envState = EnvState::Attack;
}

void SIDVoice::noteOff()
{
    envState = EnvState::Release;
}

float SIDVoice::nextSample()
{
    // If no APVTS pointer set, return silence
    if (apvtsPtr == nullptr)
        return 0.0f;
    
    // Get current parameter values in real-time!
    float attack = apvtsPtr->getRawParameterValue("attack")->load();
    float decay = apvtsPtr->getRawParameterValue("decay")->load();
    float sustain = apvtsPtr->getRawParameterValue("sustain")->load();
    float release = apvtsPtr->getRawParameterValue("release")->load();
    int waveform = static_cast<int>(apvtsPtr->getRawParameterValue("waveform")->load());
    int waveform2 = static_cast<int>(apvtsPtr->getRawParameterValue("waveform2")->load());
    float waveformMix = apvtsPtr->getRawParameterValue("waveformMix")->load();
    float pulseWidth = apvtsPtr->getRawParameterValue("pulseWidth")->load();
    float pwmRate = apvtsPtr->getRawParameterValue("pwmRate")->load();
    float pwmDepth = apvtsPtr->getRawParameterValue("pwmDepth")->load();
    float cutoff = apvtsPtr->getRawParameterValue("filterCutoff")->load();
    float resonance = apvtsPtr->getRawParameterValue("filterResonance")->load();
    int filterType = static_cast<int>(apvtsPtr->getRawParameterValue("filterType")->load());
    float ringMod = apvtsPtr->getRawParameterValue("ringMod")->load();
    
    // Calculate envelope rates from times
    float attackRate = 1.0f / (attack * static_cast<float>(sampleRate));
    float decayRate = 1.0f / (decay * static_cast<float>(sampleRate));
    float releaseRate = 1.0f / (release * static_cast<float>(sampleRate));
    
    // Update envelope
    switch (envState)
    {
        case EnvState::Idle:
            envLevel = 0.0f;
            break;
            
        case EnvState::Attack:
            envLevel += attackRate;
            if (envLevel >= 1.0f)
            {
                envLevel = 1.0f;
                envState = EnvState::Decay;
            }
            break;
            
        case EnvState::Decay:
            envLevel -= decayRate * (1.0f - sustain);
            if (envLevel <= sustain)
            {
                envLevel = sustain;
                envState = EnvState::Sustain;
            }
            break;
            
        case EnvState::Sustain:
            envLevel = sustain;
            break;
            
        case EnvState::Release:
            envLevel -= releaseRate;
            if (envLevel <= 0.0f)
            {
                envLevel = 0.0f;
                envState = EnvState::Idle;
                currentNote = -1;
            }
            break;
    }
    
    // Update oscillator waveforms in real-time
    oscillator.setWaveform(waveform);
    oscillator.setSecondaryWaveform(waveform2);
    oscillator.setWaveformMix(waveformMix);
    
    // Update LFO for pulse width modulation
    lfoPhase += pwmRate / static_cast<float>(sampleRate);
    if (lfoPhase >= 1.0f)
        lfoPhase -= 1.0f;
    
    // Calculate modulated pulse width
    float lfoValue = std::sin(lfoPhase * 2.0f * juce::MathConstants<float>::pi);
    float modulatedPulseWidth = pulseWidth + (lfoValue * pwmDepth);
    modulatedPulseWidth = juce::jlimit(0.01f, 0.99f, modulatedPulseWidth);
    
    // Update oscillator with modulated pulse width
    oscillator.setPulseWidth(modulatedPulseWidth);
    
    // Update filter parameters in real-time
    filter.setCutoffFrequency(cutoff);
    filter.setResonance(resonance);
    
    // Update filter type in real-time
    static int lastFilterType = -1;
    if (filterType != lastFilterType)
    {
        switch (filterType)
        {
            case 0: 
                filter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
                break;
            case 1:
                filter.setType(juce::dsp::StateVariableTPTFilterType::highpass);
                break;
            case 2:
                filter.setType(juce::dsp::StateVariableTPTFilterType::bandpass);
                break;
        }
        lastFilterType = filterType;
    }
    
    // Generate oscillator output
    float oscOutput = oscillator.nextSample();
    
    // Apply ring modulation in real-time
    if (ringMod > 0.0f)
    {
        float ringModSource = ringModOscillator.nextSample();
        float ringModded = oscOutput * ringModSource;
        oscOutput = oscOutput * (1.0f - ringMod) + ringModded * ringMod;
    }
    
    // Apply envelope
    float output = oscOutput * envLevel * velocity;
    
    // Apply filter
    output = filter.processSample(0, output);
    
    return output;
}
