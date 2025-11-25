#pragma once

#include <JuceHeader.h>
#include <vector>

/**
 * Preset Manager for classic C64 game sounds
 * Includes presets from iconic games
 */

struct SIDPreset
{
    juce::String name;
    juce::String game;
    
    // Envelope
    float attack;
    float decay;
    float sustain;
    float release;
    
    // Oscillator
    int waveform;
    int waveform2;
    float waveformMix;
    float pulseWidth;
    
    // PWM
    float pwmRate;
    float pwmDepth;
    
    // Filter
    float filterCutoff;
    float filterResonance;
    int filterType;
    
    // Effects
    float ringMod;
    float volume;
};

class PresetManager
{
public:
    PresetManager();
    
    int getNumPresets() const { return static_cast<int>(presets.size()); }
    const SIDPreset& getPreset(int index) const;
    juce::StringArray getPresetNames() const;
    
    void loadPreset(int index, juce::AudioProcessorValueTreeState& apvts);
    
private:
    std::vector<SIDPreset> presets;
    void createFactoryPresets();
};
