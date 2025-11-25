#pragma once

#include <JuceHeader.h>

/**
 * Enhanced SIDOscillator with PolyBLEP anti-aliasing
 * Produces much cleaner waveforms without aliasing artifacts
 */
class SIDOscillator
{
public:
    enum Waveform
    {
        Sawtooth = 0,
        Pulse = 1,
        Triangle = 2,
        Noise = 3
    };
    
    SIDOscillator();
    
    void setSampleRate(double sampleRate);
    void setFrequency(float frequency);
    void setWaveform(int waveform);
    void setSecondaryWaveform(int waveform);
    void setWaveformMix(float mix);
    void setPulseWidth(float width);
    void reset();
    
    float nextSample();
    
private:
    float generateWaveform(int waveformType);
    float generateSawtooth();
    float generatePulse();
    float generateTriangle();
    float generateNoise();
    
    // PolyBLEP function for anti-aliasing
    float polyBLEP(float t);
    
    double sampleRate = 44100.0;
    float frequency = 440.0f;
    float phase = 0.0f;
    float phaseIncrement = 0.0f;
    
    int primaryWaveform = Sawtooth;
    int secondaryWaveform = Pulse;
    float waveformMix = 0.0f;
    float pulseWidth = 0.5f;
    
    // For noise generation
    juce::Random random;
    float noiseValue = 0.0f;
    int noiseSampleCount = 0;
};
