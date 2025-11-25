#pragma once

#include <JuceHeader.h>
#include "SIDVoice.h"
#include "PresetManager.h"

//==============================================================================
/**
 * Enhanced SID Chip Emulator VST V3.0
 * PolyBLEP + Classic Game Presets + Improved GUI
 */
class SIDVSTAudioProcessor : public juce::AudioProcessor
{
public:
    //==============================================================================
    SIDVSTAudioProcessor();
    ~SIDVSTAudioProcessor() override;

    //==============================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Parameter tree
    juce::AudioProcessorValueTreeState apvts;
    
    // Preset manager
    PresetManager presetManager;
    void loadPreset(int index);

private:
    //==============================================================================
    // Helper methods for MIDI and audio rendering
    void splitBufferByEvents(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);
    void handleMIDI(uint8_t data0, uint8_t data1, uint8_t data2);
    void render(juce::AudioBuffer<float>& buffer, int sampleCount, int bufferOffset);
    
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    // SID chip voices with polyphony
    static constexpr int NUM_VOICES = 8;
    std::array<SIDVoice, NUM_VOICES> voices;
    
    int lastNote = -1;
    int currentVoice = 0;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SIDVSTAudioProcessor)
};
