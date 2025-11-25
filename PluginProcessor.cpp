#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SIDVSTAudioProcessor::SIDVSTAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if !JucePlugin_IsMidiEffect
#if !JucePlugin_IsSynth
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
    ),
#else
    :
#endif
    apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

SIDVSTAudioProcessor::~SIDVSTAudioProcessor()
{
}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout SIDVSTAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    
    // ADSR Envelope
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "attack", "Attack", 
        juce::NormalisableRange<float>(0.001f, 2.0f, 0.001f), 0.01f));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "decay", "Decay", 
        juce::NormalisableRange<float>(0.001f, 2.0f, 0.001f), 0.1f));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "sustain", "Sustain", 
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.7f));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "release", "Release", 
        juce::NormalisableRange<float>(0.001f, 5.0f, 0.001f), 0.3f));
    
    // Oscillator - Primary waveform
    layout.add(std::make_unique<juce::AudioParameterInt>(
        "waveform", "Waveform", 0, 3, 0));
    
    // NEW: Secondary waveform for mixing
    layout.add(std::make_unique<juce::AudioParameterInt>(
        "waveform2", "Waveform 2", 0, 3, 1));
    
    // NEW: Waveform mix amount (0 = only waveform1, 1 = only waveform2)
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "waveformMix", "Wave Mix", 
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f));
    
    // Pulse width
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "pulseWidth", "Pulse Width", 
        juce::NormalisableRange<float>(0.01f, 0.99f, 0.01f), 0.5f));
    
    // NEW: LFO for pulse width modulation
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "pwmRate", "PWM Rate", 
        juce::NormalisableRange<float>(0.1f, 20.0f, 0.1f), 5.0f));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "pwmDepth", "PWM Depth", 
        juce::NormalisableRange<float>(0.0f, 0.4f, 0.01f), 0.0f));
    
    // Filter cutoff
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "filterCutoff", "Filter Cutoff", 
        juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.3f), 2000.0f));
    
    // Filter resonance
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "filterResonance", "Filter Resonance", 
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.1f), 0.7f));
    
    // NEW: Filter type (0=LP, 1=HP, 2=BP)
    layout.add(std::make_unique<juce::AudioParameterInt>(
        "filterType", "Filter Type", 0, 2, 0));
    
    // NEW: Ring modulation amount
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "ringMod", "Ring Mod", 
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f));
    
    // Master volume
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "volume", "Volume", 
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.7f));
    
    return layout;
}

//==============================================================================
const juce::String SIDVSTAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool SIDVSTAudioProcessor::acceptsMidi() const
{
#if JucePlugin_WantsMidiInput
    return true;
#else
    return false;
#endif
}

bool SIDVSTAudioProcessor::producesMidi() const
{
#if JucePlugin_ProducesMidiOutput
    return true;
#else
    return false;
#endif
}

bool SIDVSTAudioProcessor::isMidiEffect() const
{
#if JucePlugin_IsMidiEffect
    return true;
#else
    return false;
#endif
}

double SIDVSTAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int SIDVSTAudioProcessor::getNumPrograms()
{
    return 1;
}

int SIDVSTAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SIDVSTAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String SIDVSTAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void SIDVSTAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

//==============================================================================
void SIDVSTAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    
    // Initialize all voices
    for (auto& voice : voices)
    {
        voice.setSampleRate(sampleRate);
        voice.setAPVTS(&apvts);  // Give each voice access to parameters!
        voice.reset();
    }
}

void SIDVSTAudioProcessor::releaseResources()
{
}

bool SIDVSTAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
#if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
#else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

#if !JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
#endif

    return true;
#endif
}

//==============================================================================
void SIDVSTAudioProcessor::splitBufferByEvents(juce::AudioBuffer<float>& buffer, 
                                                juce::MidiBuffer& midiMessages)
{
    int bufferOffset = 0;
    
    for (const auto metadata : midiMessages)
    {
        // Render audio up to this event
        int samplesThisSegment = metadata.samplePosition - bufferOffset;
        if (samplesThisSegment > 0)
        {
            render(buffer, samplesThisSegment, bufferOffset);
            bufferOffset += samplesThisSegment;
        }
        
        // Handle MIDI message
        if (metadata.numBytes <= 3)
        {
            uint8_t data1 = (metadata.numBytes >= 2) ? metadata.data[1] : 0;
            uint8_t data2 = (metadata.numBytes == 3) ? metadata.data[2] : 0;
            handleMIDI(metadata.data[0], data1, data2);
        }
    }
    
    // Render remaining audio
    int samplesLastSegment = buffer.getNumSamples() - bufferOffset;
    if (samplesLastSegment > 0)
    {
        render(buffer, samplesLastSegment, bufferOffset);
    }
    
    midiMessages.clear();
}

void SIDVSTAudioProcessor::handleMIDI(uint8_t data0, uint8_t data1, uint8_t data2)
{
    uint8_t status = data0 & 0xF0;
    
    if (status == 0x90)  // Note On
    {
        int note = data1;
        int velocity = data2;
        
        if (velocity > 0)
        {
            // Much simpler! Just pass note and velocity
            // The voice will read all other parameters in real-time
            voices[currentVoice].noteOn(note, velocity);
            lastNote = note;
            currentVoice = (currentVoice + 1) % NUM_VOICES;
        }
        else
        {
            // Velocity 0 = note off
            for (auto& voice : voices)
            {
                if (voice.isPlayingNote(note))
                    voice.noteOff();
            }
        }
    }
    else if (status == 0x80)  // Note Off
    {
        int note = data1;
        for (auto& voice : voices)
        {
            if (voice.isPlayingNote(note))
                voice.noteOff();
        }
    }
}

void SIDVSTAudioProcessor::render(juce::AudioBuffer<float>& buffer, 
                                  int sampleCount, int bufferOffset)
{
    float volume = apvts.getRawParameterValue("volume")->load();
    
    // Clear this segment
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        buffer.clear(channel, bufferOffset, sampleCount);
    }
    
    // Render all active voices
    for (auto& voice : voices)
    {
        if (voice.isActive())
        {
            for (int sample = 0; sample < sampleCount; ++sample)
            {
                float output = voice.nextSample() * volume;
                
                for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
                {
                    buffer.addSample(channel, bufferOffset + sample, output);
                }
            }
        }
    }
}

void SIDVSTAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, 
                                        juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    
    // Clear unused input channels
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());
    
    // Process MIDI and render audio
    splitBufferByEvents(buffer, midiMessages);
}

//==============================================================================
bool SIDVSTAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* SIDVSTAudioProcessor::createEditor()
{
    return new SIDVSTAudioProcessorEditor(*this);
}

//==============================================================================
void SIDVSTAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void SIDVSTAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

//==============================================================================
void SIDVSTAudioProcessor::loadPreset(int index)
{
    presetManager.loadPreset(index, apvts);
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SIDVSTAudioProcessor();
}
