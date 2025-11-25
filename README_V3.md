# SID Chip Emulator V3.0 - MAJOR UPDATE! 🎮

## 🎉 What's New in V3.0

This is a MASSIVE upgrade with **4 major new features**:

### 1. ✨ **PolyBLEP Anti-Aliasing**
- Professional-grade waveform generation
- Eliminates harsh digital artifacts
- Cleaner, warmer sound at all frequencies
- Based on academic research papers
- No more aliasing on sawtooth and pulse waves!

### 2. 🎵 **Classic C64 Game Presets**
- **12 Authentic Presets** from legendary games:
  - **Last Ninja** (2 presets) - Atmospheric bass & mystical leads
  - **Commando** (2 presets) - Heavy war bass & aggressive leads
  - **Monty on the Run** (2 presets) - Fast arpeggios & energetic leads
  - **Ghostbusters** (2 presets) - Iconic theme sounds
  - **International Karate** (2 presets) - Percussive hits & yells
  - **Classic SID** (2 bonus presets) - PWM sweeps & metal bells

### 3. 🎨 **Improved GUI**
- **Bigger window**: 850x700 (was 700x600)
- **Fixed text overlap** on "Pulse Width Modulation"
- **Preset selector** dropdown at top
- Better spacing between all controls
- Larger, more readable labels
- More professional layout

### 4. 🏗️ **Better Architecture**
- Cleaner code structure
- Preset system ready for expansion
- Easier to add your own presets
- More maintainable codebase

---

## 📊 What is PolyBLEP?

**PolyBLEP** = **Poly**nomial **B**and-**L**imited st**EP** function

### The Problem It Solves

Naive digital waveforms (like simple sawtooth or pulse) create harsh "steps" that cause **aliasing** - unwanted high-frequency noise that sounds metallic and digital.

### How PolyBLEP Works

At the exact moment a waveform has a discontinuity (sharp transition), PolyBLEP adds a small correction that smooths it out. This removes frequencies above the Nyquist limit without affecting the fundamental sound.

**Result:** Much cleaner, more analog-sounding waveforms!

### Before vs After

**Without PolyBLEP:**
```
High frequencies → Harsh aliasing artifacts
Sounds digital and harsh
Especially bad at high notes
```

**With PolyBLEP:**
```
High frequencies → Clean and smooth
Sounds warm and analog
Perfect at all frequencies
```

---

## 🎮 Classic Game Presets Explained

### Last Ninja Presets

**Ninja Bass**
- Deep, resonant bass typical of Rob Hubbard's style
- Saw + Triangle blend for warmth
- Heavy filter resonance

**Ninja Lead**  
- Sweeping PWM lead
- Atmospheric and mystical
- Perfect for melodies

### Commando Presets

**War Bass**
- Instant attack, no sustain
- Very short, punchy
- Extremely resonant filter for that "thump"

**War Lead**
- Aggressive sawtooth
- Bright and cutting
- Slight ring modulation for edge

### Monty on the Run Presets

**Monty Arp**
- Fast attack/release for rapid arpeggios
- Saw + Pulse blend
- High resonance

**Monty Lead**
- Fast PWM for energy
- Rob Hubbard's signature sound
- Bright and lively

### Ghostbusters Presets

**GB Bass**
- The iconic bass line sound
- Smooth and groovy
- Moderate resonance

**GB Theme**
- Recognizable PWM sweep
- Classic 80s synth sound
- Medium filter

### International Karate Presets

**Karate Hit**
- Percussive noise burst
- Ring modulated for metallic impact
- High-pass filtered

**Karate Yell**
- Saw + Noise for vocal-like quality
- Band-pass filter for formants
- Short and punchy

### Classic SID Bonus Presets

**PWM Sweep**
- Slow, lush pad sound
- Wide pulse width modulation
- Long attack and release

**Metal Bell**
- Heavy ring modulation
- Long decay, no sustain
- Band-pass filter for bell-like tone

---

## 🎹 Quick Start

### Testing Presets

1. **Launch the plugin**
2. **Top-right dropdown**: Select a preset
3. **Play notes** - preset loads instantly!
4. **Try these first:**
   - "Last Ninja: Ninja Bass" - Hold a low note
   - "Ghostbusters: GB Theme" - Play the theme!
   - "Int'l Karate: Karate Hit" - Percussive punch

### Hearing PolyBLEP in Action

1. Set waveform to **Sawtooth (0)**
2. Play a **high note** (C6 or higher)
3. **Without PolyBLEP**: Would sound harsh and digital
4. **With PolyBLEP**: Sounds smooth and clean!

---

## 📦 Files Included (10 files)

### C++ Source (10 files total)

**Core Files:**
1. PluginProcessor.h
2. PluginProcessor.cpp
3. PluginEditor.h
4. PluginEditor.cpp

**Audio Engine:**
5. SIDVoice.h
6. SIDVoice.cpp
7. SIDOscillator.h
8. SIDOscillator.cpp (NEW: PolyBLEP implementation!)

**Preset System:**
9. PresetManager.h (NEW!)
10. PresetManager.cpp (NEW!)

---

## 🔧 Installation

**Same process as before:**

1. Open Projucer
2. Create new Plug-in → Basic project
3. Add **juce_dsp module**
4. Delete default source files
5. Add all 10 files from this package
6. Export to Visual Studio
7. Build Release x64
8. Enjoy!

**See SETUP_GUIDE.md for detailed instructions**

---

## 🆚 Version Comparison

| Feature | V2.0 Enhanced | V3.0 NEW |
|---------|---------------|----------|
| **Waveform Quality** | Naive (some aliasing) | PolyBLEP (clean!) |
| **Presets** | None | 12 classic games |
| **GUI Size** | 700x600 | 850x700 |
| **Text Overlap** | Yes (PWM section) | Fixed! |
| **Preset Browser** | No | Yes (dropdown) |
| **Total Files** | 8 | 10 |

---

## 🎵 Sound Design with Presets

### Modifying Presets

1. **Load a preset** from dropdown
2. **Tweak parameters** to taste
3. Parameters update in real-time!
4. Create your own variations

### Creating New Presets

Edit `PresetManager.cpp` to add your own:

```cpp
presets.push_back({
    "My Sound",
    "My Game",
    0.01f,    // attack
    0.2f,     // decay
    0.7f,     // sustain
    0.3f,     // release
    0,        // waveform (saw)
    2,        // waveform2 (triangle)
    0.3f,     // mix
    0.5f,     // pulseWidth
    5.0f,     // pwmRate
    0.2f,     // pwmDepth
    1500.0f,  // filterCutoff
    3.0f,     // filterResonance
    0,        // filterType (LP)
    0.0f,     // ringMod
    0.7f      // volume
});
```

---

## 📚 Technical Details

### PolyBLEP Algorithm

Located in `SIDOscillator.cpp`:

```cpp
float SIDOscillator::polyBLEP(float t)
{
    float dt = phaseIncrement;
    
    if (t < dt)
    {
        t /= dt;
        return t + t - t * t - 1.0f;
    }
    else if (t > 1.0f - dt)
    {
        t = (t - 1.0f) / dt;
        return t * t + t + t + 1.0f;
    }
    else
    {
        return 0.0f;
    }
}
```

Applied to sawtooth and pulse waveforms at discontinuities.

### Preset System Architecture

```
PresetManager
  ├── createFactoryPresets()  // Load all 12 presets
  ├── getPresetNames()        // For GUI dropdown
  └── loadPreset(index)       // Apply preset to APVTS
```

### GUI Layout

```
┌──────────────────────────────────────────────────────────┐
│                  SID CHIP EMULATOR V3.0                  │
├──────────────────────────────┬───────────────────────────┤
│ PRESET: [Dropdown Selector]  │                           │
├──────────────────────────────┴───────────────────────────┤
│    ENVELOPE                  │  FILTER & EFFECTS         │
│  [A] [D] [S] [R]             │  [Cutoff]                 │
│                              │  [Resonance]              │
│    OSCILLATOR                │  [FilterType]             │
│  [W1] [W2] [Mix] [PW]        │  [RingMod]                │
│                              │  [Volume Slider]          │
│    PULSE WIDTH MODULATION    │                           │
│     [Rate] [Depth]           │                           │
└──────────────────────────────┴───────────────────────────┘
```

---

## 🎓 What You'll Learn

### Audio DSP Concepts

1. **Anti-aliasing techniques**
   - Why aliasing happens
   - How PolyBLEP solves it
   - Discontinuity correction

2. **Preset management**
   - Parameter storage
   - State management
   - APVTS integration

3. **Professional GUI design**
   - Layout management
   - User workflow
   - Visual hierarchy

### C++ Skills

1. **Design patterns**
   - Manager classes
   - Data structures
   - Separation of concerns

2. **JUCE framework**
   - ComboBox components
   - Parameter automation
   - State persistence

---

## 🚀 Performance

### CPU Usage

**PolyBLEP overhead:** Negligible!
- 2-3 extra calculations per sample
- Modern CPUs handle this easily
- No audible latency

**Preset loading:** Instant
- All in memory
- No file I/O
- Smooth switching

---

## 🎮 Recreating C64 Classics

### Last Ninja Theme (Simplified)

```
Preset: Ninja Bass
Notes: C2 - E2 - G2 - A2
Pattern: Slow, held notes
BPM: ~100
```

### Commando Main Theme

```
Preset: War Bass
Notes: C1 - C1 - C2 - G1 (fast)
Pattern: Staccato, rapid fire
BPM: ~140
```

### Ghostbusters

```
Preset: GB Theme  
Notes: C3 - Bb2 - C3 - Bb2 - A2 - G2
Pattern: Famous hook line
BPM: ~115
```

---

## 💡 Tips & Tricks

### Getting the Most from Presets

1. **Layer sounds**: Use multiple instances with different presets
2. **Automate parameters**: Record knob movements in your DAW
3. **Blend presets**: Start with a preset, then modify
4. **Study the values**: Learn what makes each sound work

### Best Practices

1. **Start with presets** to learn the synth
2. **Modify gradually** to understand parameters
3. **Save your favorites** (write them down!)
4. **Experiment wildly** - you can always reload presets

---

## 🐛 Troubleshooting

### Presets Won't Load

1. Make sure `PresetManager.cpp` is in the project
2. Check that `#include "PresetManager.h"` is in PluginProcessor.h
3. Rebuild completely (Clean + Build)

### Text Still Overlaps

1. Window might not be 850x700 - check `setSize()` in PluginEditor.cpp
2. Rebuild and restart plugin host/DAW

### PolyBLEP Not Working

1. Verify `polyBLEP()` method exists in SIDOscillator.cpp
2. Check it's called in `generateSawtooth()` and `generatePulse()`
3. Rebuild

---

## 🎊 What's Next?

### Possible Future Features

1. **User preset saving** - Save your own presets to disk
2. **More game presets** - Ultima, Castlevania, etc.
3. **Oscillator sync** - Hard sync like real SID
4. **ADSR visualization** - See the envelope shape
5. **Spectrum analyzer** - See what you're hearing

---

## 📄 Files Overview

```
SID_VST_V3/
├── PluginProcessor.h/cpp     (Updated with PresetManager)
├── PluginEditor.h/cpp         (Larger, preset dropdown)
├── SIDVoice.h/cpp             (Unchanged from V2)
├── SIDOscillator.h/cpp        (NEW: PolyBLEP algorithm!)
└── PresetManager.h/cpp        (NEW: 12 game presets!)
```

---

## 🎉 Congratulations!

You now have:
- ✅ Professional anti-aliasing
- ✅ 12 authentic C64 game sounds
- ✅ Beautiful, spacious GUI
- ✅ Easy preset browsing
- ✅ Clean, maintainable code

**Make some retro music!** 🎮🎵

---

**Version**: 3.0  
**Date**: November 2024  
**Compatibility**: JUCE 7.x, VS 2022, Windows 10/11  
**New Files**: PresetManager.h/cpp  
**Updated Files**: All except SIDVoice  
**Total Presets**: 12 (5 games + 2 bonus)
