#include "SIDOscillator.h"

SIDOscillator::SIDOscillator()
{
    reset();
}

void SIDOscillator::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
    phaseIncrement = frequency / static_cast<float>(sampleRate);
}

void SIDOscillator::setFrequency(float newFrequency)
{
    frequency = newFrequency;
    phaseIncrement = frequency / static_cast<float>(sampleRate);
}

void SIDOscillator::setWaveform(int waveform)
{
    primaryWaveform = juce::jlimit(0, 3, waveform);
}

void SIDOscillator::setSecondaryWaveform(int waveform)
{
    secondaryWaveform = juce::jlimit(0, 3, waveform);
}

void SIDOscillator::setWaveformMix(float mix)
{
    waveformMix = juce::jlimit(0.0f, 1.0f, mix);
}

void SIDOscillator::setPulseWidth(float width)
{
    pulseWidth = juce::jlimit(0.01f, 0.99f, width);
}

void SIDOscillator::reset()
{
    phase = 0.0f;
    noiseValue = 0.0f;
    noiseSampleCount = 0;
}

// PolyBLEP algorithm for anti-aliasing discontinuities
// Based on "Alias-Free Digital Synthesis of Classic Analog Waveforms"
// by Valimaki and Huovilainen
float SIDOscillator::polyBLEP(float t)
{
    float dt = phaseIncrement;
    
    // 0 <= t < 1
    if (t < dt)
    {
        t /= dt;
        return t + t - t * t - 1.0f;
    }
    // -1 < t < 0
    else if (t > 1.0f - dt)
    {
        t = (t - 1.0f) / dt;
        return t * t + t + t + 1.0f;
    }
    // 0 otherwise
    else
    {
        return 0.0f;
    }
}

float SIDOscillator::nextSample()
{
    float output;
    
    // If no mixing, just use primary waveform
    if (waveformMix <= 0.001f)
    {
        output = generateWaveform(primaryWaveform);
    }
    // If fully mixed, use secondary waveform
    else if (waveformMix >= 0.999f)
    {
        output = generateWaveform(secondaryWaveform);
    }
    // Mix both waveforms
    else
    {
        float wave1 = generateWaveform(primaryWaveform);
        float wave2 = generateWaveform(secondaryWaveform);
        output = wave1 * (1.0f - waveformMix) + wave2 * waveformMix;
    }
    
    // Advance phase
    phase += phaseIncrement;
    if (phase >= 1.0f)
        phase -= 1.0f;
    
    return output;
}

float SIDOscillator::generateWaveform(int waveformType)
{
    switch (waveformType)
    {
        case Sawtooth:
            return generateSawtooth();
        case Pulse:
            return generatePulse();
        case Triangle:
            return generateTriangle();
        case Noise:
            return generateNoise();
        default:
            return 0.0f;
    }
}

float SIDOscillator::generateSawtooth()
{
    // Naive sawtooth
    float value = 2.0f * phase - 1.0f;
    
    // Apply PolyBLEP to smooth the discontinuity at phase wrap
    value -= polyBLEP(phase);
    
    return value;
}

float SIDOscillator::generatePulse()
{
    float value;
    
    // Naive pulse wave
    if (phase < pulseWidth)
        value = 1.0f;
    else
        value = -1.0f;
    
    // Apply PolyBLEP at both rising and falling edges
    value += polyBLEP(phase);                    // Rising edge at 0
    value -= polyBLEP(fmodf(phase + 1.0f - pulseWidth, 1.0f));  // Falling edge at pulseWidth
    
    return value;
}

float SIDOscillator::generateTriangle()
{
    // Triangle wave (doesn't need PolyBLEP - no discontinuities)
    float output;
    if (phase < 0.5f)
        output = 4.0f * phase - 1.0f;
    else
        output = -4.0f * phase + 3.0f;
    
    return output;
}

float SIDOscillator::generateNoise()
{
    // Generate new random value periodically
    noiseSampleCount++;
    int noiseUpdateRate = static_cast<int>(sampleRate / frequency);
    
    if (noiseSampleCount >= noiseUpdateRate)
    {
        noiseValue = random.nextFloat() * 2.0f - 1.0f;
        noiseSampleCount = 0;
    }
    
    return noiseValue;
}
