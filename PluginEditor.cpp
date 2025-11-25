#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SIDVSTAudioProcessorEditor::SIDVSTAudioProcessorEditor(SIDVSTAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(850, 700);  // Bigger window to fit everything!
    
    // Configure title
    titleLabel.setText("SID CHIP EMULATOR V3.0", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(28.0f, juce::Font::bold));
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xff40e0d0));
    addAndMakeVisible(titleLabel);
    
    // Setup preset selector
    presetLabel.setText("PRESET:", juce::dontSendNotification);
    presetLabel.setFont(juce::FontOptions(14.0f, juce::Font::bold));
    presetLabel.setColour(juce::Label::textColourId, juce::Colour(0xff40e0d0));
    presetLabel.setJustificationType(juce::Justification::centredRight);
    addAndMakeVisible(presetLabel);
    
    presetSelector.addItemList(audioProcessor.presetManager.getPresetNames(), 1);
    presetSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff16213e));
    presetSelector.setColour(juce::ComboBox::textColourId, juce::Colours::white);
    presetSelector.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff40e0d0));
    presetSelector.setColour(juce::ComboBox::arrowColourId, juce::Colour(0xff40e0d0));
    presetSelector.onChange = [this]
    {
        int index = presetSelector.getSelectedItemIndex();
        if (index >= 0)
            audioProcessor.loadPreset(index);
    };
    addAndMakeVisible(presetSelector);
    
    // Helper lambda to setup sliders and labels
    auto setupSlider = [this](juce::Slider& slider, juce::Label& label, 
                             const juce::String& labelText, 
                             juce::Slider::SliderStyle style)
    {
        slider.setSliderStyle(style);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
        slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xff40e0d0));
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff40e0d0));
        addAndMakeVisible(slider);
        
        label.setText(labelText, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        label.setColour(juce::Label::textColourId, juce::Colours::white);
        label.attachToComponent(&slider, false);
        addAndMakeVisible(label);
    };
    
    // Setup ADSR sliders
    setupSlider(attackSlider, attackLabel, "Attack", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(decaySlider, decayLabel, "Decay", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(sustainSlider, sustainLabel, "Sustain", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(releaseSlider, releaseLabel, "Release", juce::Slider::RotaryHorizontalVerticalDrag);
    
    // Setup oscillator sliders
    setupSlider(waveformSlider, waveformLabel, "Wave 1", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(waveform2Slider, waveform2Label, "Wave 2", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(waveformMixSlider, waveformMixLabel, "Mix", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(pulseWidthSlider, pulseWidthLabel, "PW", juce::Slider::RotaryHorizontalVerticalDrag);
    
    // Setup PWM sliders
    setupSlider(pwmRateSlider, pwmRateLabel, "PWM Rate", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(pwmDepthSlider, pwmDepthLabel, "PWM Depth", juce::Slider::RotaryHorizontalVerticalDrag);
    
    // Setup filter sliders
    setupSlider(filterCutoffSlider, filterCutoffLabel, "Cutoff", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(filterResonanceSlider, filterResonanceLabel, "Resonance", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(filterTypeSlider, filterTypeLabel, "Filter Type", juce::Slider::RotaryHorizontalVerticalDrag);
    
    // Setup effects and volume
    setupSlider(ringModSlider, ringModLabel, "Ring Mod", juce::Slider::RotaryHorizontalVerticalDrag);
    setupSlider(volumeSlider, volumeLabel, "Volume", juce::Slider::LinearVertical);
    
    // Create attachments
    attackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "attack", attackSlider);
    decayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "decay", decaySlider);
    sustainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "sustain", sustainSlider);
    releaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "release", releaseSlider);
    
    waveformAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "waveform", waveformSlider);
    waveform2Attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "waveform2", waveform2Slider);
    waveformMixAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "waveformMix", waveformMixSlider);
    pulseWidthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "pulseWidth", pulseWidthSlider);
    
    pwmRateAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "pwmRate", pwmRateSlider);
    pwmDepthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "pwmDepth", pwmDepthSlider);
    
    filterCutoffAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "filterCutoff", filterCutoffSlider);
    filterResonanceAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "filterResonance", filterResonanceSlider);
    filterTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "filterType", filterTypeSlider);
    
    ringModAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "ringMod", ringModSlider);
    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.apvts, "volume", volumeSlider);
}

SIDVSTAudioProcessorEditor::~SIDVSTAudioProcessorEditor()
{
}

//==============================================================================
void SIDVSTAudioProcessorEditor::paint(juce::Graphics& g)
{
    // C64-inspired gradient background
    g.fillAll(juce::Colour(0xff0a0a1a));
    
    juce::ColourGradient gradient(
        juce::Colour(0xff1a1a3e), 0, 0,
        juce::Colour(0xff0a0a1a), 0, getHeight(),
        false);
    g.setGradientFill(gradient);
    g.fillAll();
    
    // Panel backgrounds with C64 blue theme - BIGGER SECTIONS
    g.setColour(juce::Colour(0xff16213e));
    g.fillRoundedRectangle(20, 110, 420, 200, 10);   // ADSR section
    g.fillRoundedRectangle(20, 330, 420, 200, 10);   // Oscillator section  
    g.fillRoundedRectangle(20, 550, 420, 120, 10);   // PWM section (more space!)
    g.fillRoundedRectangle(460, 110, 370, 560, 10);  // Filter & Effects section
    
    // Section titles with cyan accent
    g.setColour(juce::Colour(0xff40e0d0));
    g.setFont(juce::FontOptions(18.0f, juce::Font::bold));  // Bigger font
    g.drawText("ENVELOPE", 20, 115, 420, 25, juce::Justification::centred);
    g.drawText("OSCILLATOR", 20, 335, 420, 25, juce::Justification::centred);
    g.drawText("PULSE WIDTH MODULATION", 20, 555, 420, 25, juce::Justification::centred);
    g.drawText("FILTER & EFFECTS", 460, 115, 370, 25, juce::Justification::centred);
    
    // Decorative lines
    g.setColour(juce::Colour(0xff40e0d0));
    g.drawLine(20.0f, 95.0f, 830.0f, 95.0f, 2.0f);
}

void SIDVSTAudioProcessorEditor::resized()
{
    // Title
    titleLabel.setBounds(0, 10, getWidth(), 40);
    
    // Preset selector (top right)
    presetLabel.setBounds(450, 60, 80, 25);
    presetSelector.setBounds(540, 60, 290, 25);
    
    int knobSize = 85;  // Slightly bigger knobs
    
    // ADSR Envelope section (more spaced out)
    int adsrY = 160;
    attackSlider.setBounds(45, adsrY, knobSize, knobSize);
    decaySlider.setBounds(145, adsrY, knobSize, knobSize);
    sustainSlider.setBounds(245, adsrY, knobSize, knobSize);
    releaseSlider.setBounds(345, adsrY, knobSize, knobSize);
    
    // Oscillator section (more space)
    int oscY = 380;
    waveformSlider.setBounds(45, oscY, knobSize, knobSize);
    waveform2Slider.setBounds(145, oscY, knobSize, knobSize);
    waveformMixSlider.setBounds(245, oscY, knobSize, knobSize);
    pulseWidthSlider.setBounds(345, oscY, knobSize, knobSize);
    
    // PWM section (plenty of space now!)
    int pwmY = 600;
    pwmRateSlider.setBounds(145, pwmY, knobSize, knobSize);
    pwmDepthSlider.setBounds(295, pwmY, knobSize, knobSize);
    
    // Filter section (right side, more vertical space)
    int filterY = 160;
    filterCutoffSlider.setBounds(480, filterY, knobSize, knobSize);
    filterResonanceSlider.setBounds(480, filterY + 110, knobSize, knobSize);
    filterTypeSlider.setBounds(480, filterY + 220, knobSize, knobSize);
    
    // Effects (right side, bottom)
    ringModSlider.setBounds(480, filterY + 330, knobSize, knobSize);
    
    // Volume slider (far right, vertical, taller)
    volumeSlider.setBounds(720, filterY, 60, 380);
}
