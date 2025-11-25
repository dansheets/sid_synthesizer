#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
 * Enhanced GUI for SID VST with new controls
 */
class SIDVSTAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    SIDVSTAudioProcessorEditor(SIDVSTAudioProcessor&);
    ~SIDVSTAudioProcessorEditor() override;

    //==============================================================================
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SIDVSTAudioProcessor& audioProcessor;
    
    // Preset selector
    juce::ComboBox presetSelector;
    juce::Label presetLabel;
    
    // Envelope sliders
    juce::Slider attackSlider;
    juce::Slider decaySlider;
    juce::Slider sustainSlider;
    juce::Slider releaseSlider;
    
    // Oscillator sliders
    juce::Slider waveformSlider;
    juce::Slider waveform2Slider;
    juce::Slider waveformMixSlider;
    juce::Slider pulseWidthSlider;
    
    // PWM sliders
    juce::Slider pwmRateSlider;
    juce::Slider pwmDepthSlider;
    
    // Filter sliders
    juce::Slider filterCutoffSlider;
    juce::Slider filterResonanceSlider;
    juce::Slider filterTypeSlider;
    
    // Effects sliders
    juce::Slider ringModSlider;
    juce::Slider volumeSlider;
    
    // Labels
    juce::Label attackLabel, decayLabel, sustainLabel, releaseLabel;
    juce::Label waveformLabel, waveform2Label, waveformMixLabel;
    juce::Label pulseWidthLabel, pwmRateLabel, pwmDepthLabel;
    juce::Label filterCutoffLabel, filterResonanceLabel, filterTypeLabel;
    juce::Label ringModLabel, volumeLabel;
    juce::Label titleLabel;
    
    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attackAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> decayAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sustainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> releaseAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> waveformAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> waveform2Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> waveformMixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> pulseWidthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> pwmRateAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> pwmDepthAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> filterCutoffAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> filterResonanceAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> filterTypeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ringModAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SIDVSTAudioProcessorEditor)
};
