#pragma once

#include <JuceHeader.h>
#include "SIDOscillator.h"

/**
 * Enhanced SIDVoice - Now with PWM LFO and ring modulation
 * Real-time parameter updates!
 */
class SIDVoice
{
public:
    SIDVoice();
    
    void setSampleRate(double sampleRate);
    void reset();
    void setAPVTS(juce::AudioProcessorValueTreeState* apvts);
    
    void noteOn(int note, int velocity);
    void noteOff();
    
    float nextSample();
    bool isActive() const { return envLevel > 0.0001f || envState != EnvState::Idle; }
    bool isPlayingNote(int note) const { return currentNote == note && envState != EnvState::Idle; }
    
private:
    enum class EnvState
    {
        Idle,
        Attack,
        Decay,
        Sustain,
        Release
    };
    
    // Oscillators
    SIDOscillator oscillator;
    SIDOscillator ringModOscillator;
    
    // LFO for pulse width modulation
    float lfoPhase = 0.0f;
    
    // Envelope state
    EnvState envState = EnvState::Idle;
    float envLevel = 0.0f;
    
    // Filter
    juce::dsp::StateVariableTPTFilter<float> filter;
    
    // Voice parameters
    int currentNote = -1;
    float velocity = 0.0f;
    double sampleRate = 44100.0;
    
    // Pointer to parameter tree for real-time updates
    juce::AudioProcessorValueTreeState* apvtsPtr = nullptr;
};
