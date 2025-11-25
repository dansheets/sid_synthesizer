#include "PresetManager.h"

PresetManager::PresetManager()
{
    createFactoryPresets();
}

const SIDPreset& PresetManager::getPreset(int index) const
{
    return presets[juce::jlimit(0, static_cast<int>(presets.size()) - 1, index)];
}

juce::StringArray PresetManager::getPresetNames() const
{
    juce::StringArray names;
    for (const auto& preset : presets)
    {
        names.add(preset.game + ": " + preset.name);
    }
    return names;
}

void PresetManager::loadPreset(int index, juce::AudioProcessorValueTreeState& apvts)
{
    if (index < 0 || index >= static_cast<int>(presets.size()))
        return;
    
    const SIDPreset& preset = presets[index];
    
    // Load all parameters from preset
    apvts.getParameter("attack")->setValueNotifyingHost(
        apvts.getParameter("attack")->convertTo0to1(preset.attack));
    apvts.getParameter("decay")->setValueNotifyingHost(
        apvts.getParameter("decay")->convertTo0to1(preset.decay));
    apvts.getParameter("sustain")->setValueNotifyingHost(preset.sustain);
    apvts.getParameter("release")->setValueNotifyingHost(
        apvts.getParameter("release")->convertTo0to1(preset.release));
    
    apvts.getParameter("waveform")->setValueNotifyingHost(
        apvts.getParameter("waveform")->convertTo0to1(static_cast<float>(preset.waveform)));
    apvts.getParameter("waveform2")->setValueNotifyingHost(
        apvts.getParameter("waveform2")->convertTo0to1(static_cast<float>(preset.waveform2)));
    apvts.getParameter("waveformMix")->setValueNotifyingHost(preset.waveformMix);
    apvts.getParameter("pulseWidth")->setValueNotifyingHost(preset.pulseWidth);
    
    apvts.getParameter("pwmRate")->setValueNotifyingHost(
        apvts.getParameter("pwmRate")->convertTo0to1(preset.pwmRate));
    apvts.getParameter("pwmDepth")->setValueNotifyingHost(preset.pwmDepth);
    
    apvts.getParameter("filterCutoff")->setValueNotifyingHost(
        apvts.getParameter("filterCutoff")->convertTo0to1(preset.filterCutoff));
    apvts.getParameter("filterResonance")->setValueNotifyingHost(
        apvts.getParameter("filterResonance")->convertTo0to1(preset.filterResonance));
    apvts.getParameter("filterType")->setValueNotifyingHost(
        apvts.getParameter("filterType")->convertTo0to1(static_cast<float>(preset.filterType)));
    
    apvts.getParameter("ringMod")->setValueNotifyingHost(preset.ringMod);
    apvts.getParameter("volume")->setValueNotifyingHost(preset.volume);
}

void PresetManager::createFactoryPresets()
{
    // ========== LAST NINJA ==========
    // Classic atmospheric bass from Last Ninja series
    presets.push_back({
        "Ninja Bass",
        "Last Ninja",
        0.01f,    // attack
        0.15f,    // decay
        0.6f,     // sustain
        0.2f,     // release
        0,        // waveform (saw)
        2,        // waveform2 (triangle)
        0.3f,     // mix
        0.5f,     // pulseWidth
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        450.0f,   // filterCutoff (deep bass)
        4.5f,     // filterResonance (resonant)
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.75f     // volume
    });
    
    // Mystical lead sound from Last Ninja
    presets.push_back({
        "Ninja Lead",
        "Last Ninja",
        0.02f,    // attack
        0.3f,     // decay
        0.75f,    // sustain
        0.5f,     // release
        1,        // waveform (pulse)
        1,        // waveform2 (pulse)
        0.0f,     // mix
        0.5f,     // pulseWidth
        5.5f,     // pwmRate
        0.25f,    // pwmDepth (sweeping)
        2800.0f,  // filterCutoff
        2.5f,     // filterResonance
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.7f      // volume
    });
    
    // ========== COMMANDO ==========
    // Heavy, punchy bass from Commando
    presets.push_back({
        "War Bass",
        "Commando",
        0.005f,   // attack (instant)
        0.08f,    // decay (short)
        0.0f,     // sustain (none)
        0.05f,    // release (short)
        0,        // waveform (saw)
        1,        // waveform2 (pulse)
        0.4f,     // mix
        0.2f,     // pulseWidth (thin pulse)
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        380.0f,   // filterCutoff (very deep)
        6.0f,     // filterResonance (very resonant)
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.8f      // volume
    });
    
    // Aggressive lead from Commando
    presets.push_back({
        "War Lead",
        "Commando",
        0.01f,    // attack
        0.2f,     // decay
        0.8f,     // sustain
        0.3f,     // release
        0,        // waveform (saw)
        0,        // waveform2 (saw)
        0.0f,     // mix
        0.5f,     // pulseWidth
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        4500.0f,  // filterCutoff (bright)
        3.0f,     // filterResonance
        0,        // filterType (LP)
        0.15f,    // ringMod (slight metallic edge)
        0.75f     // volume
    });
    
    // ========== MONTY ON THE RUN ==========
    // Fast arpeggio bass from Monty on the Run
    presets.push_back({
        "Monty Arp",
        "Monty on the Run",
        0.005f,   // attack (very fast)
        0.12f,    // decay
        0.4f,     // sustain
        0.08f,    // release (short)
        0,        // waveform (saw)
        1,        // waveform2 (pulse)
        0.5f,     // mix (equal)
        0.45f,    // pulseWidth
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        850.0f,   // filterCutoff
        5.5f,     // filterResonance (high)
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.75f     // volume
    });
    
    // Energetic lead from Monty
    presets.push_back({
        "Monty Lead",
        "Monty on the Run",
        0.01f,    // attack
        0.25f,    // decay
        0.7f,     // sustain
        0.35f,    // release
        1,        // waveform (pulse)
        0,        // waveform2 (saw)
        0.3f,     // mix
        0.6f,     // pulseWidth
        7.0f,     // pwmRate (fast)
        0.2f,     // pwmDepth
        3500.0f,  // filterCutoff
        3.5f,     // filterResonance
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.7f      // volume
    });
    
    // ========== GHOSTBUSTERS ==========
    // Iconic Ghostbusters bass line
    presets.push_back({
        "GB Bass",
        "Ghostbusters",
        0.01f,    // attack
        0.2f,     // decay
        0.55f,    // sustain
        0.15f,    // release
        0,        // waveform (saw)
        2,        // waveform2 (triangle)
        0.35f,    // mix
        0.5f,     // pulseWidth
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        520.0f,   // filterCutoff
        4.0f,     // filterResonance
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.75f     // volume
    });
    
    // Ghostbusters theme lead
    presets.push_back({
        "GB Theme",
        "Ghostbusters",
        0.015f,   // attack
        0.3f,     // decay
        0.75f,    // sustain
        0.4f,     // release
        1,        // waveform (pulse)
        1,        // waveform2 (pulse)
        0.0f,     // mix
        0.5f,     // pulseWidth
        4.5f,     // pwmRate
        0.28f,    // pwmDepth (signature sweep)
        2200.0f,  // filterCutoff
        2.8f,     // filterResonance
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.7f      // volume
    });
    
    // ========== INTERNATIONAL KARATE ==========
    // Percussive karate hit sound
    presets.push_back({
        "Karate Hit",
        "Int'l Karate",
        0.001f,   // attack (instant)
        0.05f,    // decay (very short)
        0.0f,     // sustain (none)
        0.03f,    // release (percussive)
        3,        // waveform (noise)
        0,        // waveform2 (saw)
        0.7f,     // mix (mostly noise)
        0.5f,     // pulseWidth
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        1200.0f,  // filterCutoff
        8.0f,     // filterResonance (very high)
        1,        // filterType (HP - noise filtered)
        0.6f,     // ringMod (metallic hit)
        0.8f      // volume
    });
    
    // Karate yell/shout sound
    presets.push_back({
        "Karate Yell",
        "Int'l Karate",
        0.001f,   // attack
        0.15f,    // decay
        0.3f,     // sustain
        0.08f,    // release
        0,        // waveform (saw)
        3,        // waveform2 (noise)
        0.4f,     // mix
        0.5f,     // pulseWidth
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        2800.0f,  // filterCutoff
        5.5f,     // filterResonance
        2,        // filterType (BP - vocal)
        0.25f,    // ringMod (slight formant)
        0.75f     // volume
    });
    
    // ========== BONUS: Classic SID Sounds ==========
    // Classic PWM sweep pad
    presets.push_back({
        "PWM Sweep",
        "Classic SID",
        0.8f,     // attack (slow)
        0.5f,     // decay
        0.7f,     // sustain
        2.0f,     // release (long)
        1,        // waveform (pulse)
        1,        // waveform2 (pulse)
        0.0f,     // mix
        0.5f,     // pulseWidth
        0.4f,     // pwmRate (slow sweep)
        0.35f,    // pwmDepth (wide)
        1800.0f,  // filterCutoff
        2.2f,     // filterResonance
        0,        // filterType (LP)
        0.0f,     // ringMod
        0.65f     // volume
    });
    
    // Metallic bell using ring mod
    presets.push_back({
        "Metal Bell",
        "Classic SID",
        0.001f,   // attack (instant)
        1.5f,     // decay (long)
        0.0f,     // sustain (none)
        1.2f,     // release
        2,        // waveform (triangle)
        2,        // waveform2 (triangle)
        0.0f,     // mix
        0.5f,     // pulseWidth
        0.0f,     // pwmRate
        0.0f,     // pwmDepth
        3500.0f,  // filterCutoff
        6.0f,     // filterResonance (ringing)
        2,        // filterType (BP)
        0.85f,    // ringMod (heavy)
        0.7f      // volume
    });
}
