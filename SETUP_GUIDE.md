# Complete Guide: Building Your SID VST on Windows

This guide will walk you through every step from installing Visual Studio to compiling your first SID chip emulator VST plugin.

---

## Part 1: Install Visual Studio 2022 (Community Edition - FREE)

### Step 1: Download Visual Studio

1. Go to: https://visualstudio.microsoft.com/downloads/
2. Click **"Free download"** under **Visual Studio 2022 Community**
3. The installer file (~3 MB) will download

### Step 2: Run the Installer

1. Run the downloaded file `VisualStudioSetup.exe`
2. Click **"Continue"** when prompted
3. Wait for the installer to prepare (this takes 1-2 minutes)

### Step 3: Select Workload

When the Visual Studio Installer window opens:

1. Check **"Desktop development with C++"** 
   - This is ESSENTIAL for audio plugin development
2. On the right side panel, make sure these are selected:
   - MSVC v143 (or latest)
   - Windows 10 SDK (or 11)
   - C++ CMake tools for Windows
   
3. Click **"Install"** button (bottom right)
4. **Wait for installation** (20-40 minutes depending on internet speed)
5. When complete, click **"Launch"**

### Step 4: First Launch

1. Choose **"Not now, maybe later"** for signing in (or sign in if you want)
2. Select your preferred color theme
3. Click **"Start Visual Studio"**

---

## Part 2: Download and Install JUCE

### Step 1: Download JUCE

1. Go to: https://juce.com/get-juce/download
2. Scroll down and click **"Download JUCE"**
3. Choose **"Download ZIP"** (no need to create account for GPL version)
4. Save the file (it's about 100 MB)

### Step 2: Extract JUCE

1. Right-click the downloaded ZIP file
2. Select **"Extract All..."**
3. Extract to: `C:\JUCE`
   - Create the folder if it doesn't exist
   - Final path should be: `C:\JUCE\JUCE-7.x.x\` (where x is version number)

### Step 3: Launch Projucer

1. Navigate to `C:\JUCE\JUCE-7.x.x\`
2. Find and double-click **`Projucer.exe`**
3. First launch will ask you to set global paths

### Step 4: Set Global Paths in Projucer

1. Go to **File → Global Paths...**
2. Set these paths:
   - **Path to JUCE**: `C:\JUCE\JUCE-7.x.x`
   - **JUCE Modules**: `C:\JUCE\JUCE-7.x.x\modules`
3. Click **"OK"**

---

## Part 3: Create the SID VST Project

### Step 1: Create New Project in Projucer

1. In Projucer, click the **"New Project"** tab (left side)
2. Under **"Plug-In"**, select **"Basic"**
3. On the right:
   - **Project Name**: `SID_Emulator`
   - Make sure **"Visual Studio 2022"** is checked under Exporters
4. Click **"Create Project..."**
5. Choose location: `C:\AudioProjects\SID_Emulator`
6. Click **"Select Folder"**

### Step 2: Configure Project Settings

1. Click the **gear icon** (⚙️) at the top to open project settings
2. Configure these settings:
   - **Plugin Formats**: Check **VST3** and **Standalone Plugin**
   - **Plugin is a Synth**: Check this (IMPORTANT!)
   - **Plugin MIDI Input**: Check this
   - **Plugin MIDI Output**: Leave unchecked
   - **Plugin Channels**: Stereo

3. Scroll down and set:
   - **Plugin Code**: `SIDE` (4 characters, can be anything unique)
   - **Plugin Manufacturer Code**: `YrCo` (4 characters)

### Step 3: Add Your Source Files

Now we'll add the SID emulator code files you created:

1. In Projucer's **File Explorer** (left panel), expand **Source**
2. **Delete the default files**:
   - Right-click `PluginProcessor.cpp` → Delete
   - Right-click `PluginProcessor.h` → Delete
   - Right-click `PluginEditor.cpp` → Delete
   - Right-click `PluginEditor.h` → Delete

3. **Add your SID files**:
   - Right-click on **Source** folder
   - Select **"Add Existing Files..."**
   - Navigate to where you saved the SID VST files
   - Select ALL 8 files:
     - PluginProcessor.h
     - PluginProcessor.cpp
     - PluginEditor.h
     - PluginEditor.cpp
     - SIDVoice.h
     - SIDVoice.cpp
     - SIDOscillator.h
     - SIDOscillator.cpp
   - Click **"Open"**

### Step 4: Export to Visual Studio

1. At the top of Projucer, make sure **"Visual Studio 2022"** is selected in dropdown
2. Click the **large circular button** next to it (this exports the project)
3. Visual Studio 2022 will automatically open with your project

---

## Part 4: Compile the Plugin in Visual Studio

### Step 1: Configure Build Settings

When Visual Studio opens:

1. At the top, you'll see two dropdowns:
   - First dropdown: Select **"Release"** (not Debug)
   - Second dropdown: Select **"x64"** (not x86)

2. In **Solution Explorer** (right side):
   - You'll see multiple projects:
     - SID_Emulator_Standalone Plugin
     - SID_Emulator_VST3
     - SID_Emulator_SharedCode

### Step 2: Build the Standalone Version First

1. Right-click **"SID_Emulator_StandalonePlugin"**
2. Select **"Set as Startup Project"** (it will become bold)
3. Press **F7** or go to **Build → Build Solution**
4. Watch the **Output** window at bottom - should show:
   ```
   ========== Build: X succeeded, 0 failed...
   ```

### Step 3: Test the Standalone Plugin

1. Press **F5** or click the green ▶️ **"Local Windows Debugger"** button
2. A window should open with your SID synthesizer!
3. Click **"Options"** and configure audio settings
4. Try playing notes with your MIDI controller or on-screen keyboard

**If it works, congratulations! You've built your first synth!**

### Step 4: Build the VST3 Plugin

1. Right-click **"SID_Emulator_VST3"** in Solution Explorer
2. Select **"Set as Startup Project"**
3. Press **F7** to build
4. The VST3 will be automatically copied to:
   ```
   C:\Program Files\Common Files\VST3\SID_Emulator.vst3
   ```

### Step 5: Load in Your DAW

1. Open your DAW (Reaper, Ableton, FL Studio, etc.)
2. Create a new MIDI track or instrument track
3. Add a plugin → **Look for "SID_Emulator"** under your company name
4. Load it and start making C64-style sounds!

---

## Common Issues and Solutions

### Issue 1: "Cannot open include file: 'JuceHeader.h'"

**Solution:**
- Go back to Projucer
- File → Global Paths...
- Make sure JUCE path is correct: `C:\JUCE\JUCE-7.x.x`
- Click the export button again (circular button at top)
- Rebuild in Visual Studio

### Issue 2: Build Errors about "std::make_unique"

**Solution:**
- In Visual Studio, right-click the SID_Emulator_SharedCode project
- Properties → Configuration Properties → C/C++ → Language
- Set **C++ Language Standard** to **ISO C++17 Standard** or later
- Click OK and rebuild

### Issue 3: VST3 not appearing in DAW

**Solution:**
- Make sure the build succeeded (check Output window)
- Check if file exists: `C:\Program Files\Common Files\VST3\SID_Emulator.vst3`
- Restart your DAW completely
- Rescan plugins in your DAW's preferences
- Some DAWs (like Logic Pro) only load AU format, not VST3

### Issue 4: No sound when playing notes

**Solution:**
- Check that "Plugin is a Synth" is enabled in Projucer settings
- Make sure "Plugin MIDI Input" is enabled
- In your DAW, ensure you're sending MIDI to the plugin
- Check volume slider in the plugin is not at zero

### Issue 5: Visual Studio won't open from Projucer

**Solution:**
- Close Projucer
- Navigate to: `C:\AudioProjects\SID_Emulator\Builds\VisualStudio2022\`
- Double-click `SID_Emulator.sln` to open manually

---

## Understanding the File Structure

After export, your project looks like this:

```
C:\AudioProjects\SID_Emulator\
├── SID_Emulator.jucer          (Projucer project)
├── Source\                      (Your C++ code)
│   ├── PluginProcessor.h/cpp
│   ├── PluginEditor.h/cpp
│   ├── SIDVoice.h/cpp
│   └── SIDOscillator.h/cpp
├── Builds\
│   └── VisualStudio2022\
│       ├── SID_Emulator.sln    (Visual Studio solution)
│       └── x64\
│           └── Release\         (Compiled binaries)
└── JuceLibraryCode\            (Auto-generated JUCE code)
```

---

## Next Steps: Customizing Your SID Synth

Now that it compiles, you can:

1. **Modify waveforms**: Edit `SIDOscillator.cpp` to change how each waveform sounds
2. **Add ring modulation**: Implement oscillator sync and ring mod like the real SID chip
3. **Improve the filter**: Add multimode filter (LP, HP, BP) in `SIDVoice.cpp`
4. **Better GUI**: Customize colors and layout in `PluginEditor.cpp`
5. **Add presets**: Save/load different SID sounds

---

## Quick Reference: Keyboard Shortcuts

- **F7**: Build solution
- **F5**: Build and run
- **Ctrl + F5**: Run without debugging
- **F9**: Set breakpoint (for debugging)
- **Ctrl + K, Ctrl + C**: Comment selected lines
- **Ctrl + K, Ctrl + U**: Uncomment selected lines

---

## Getting Help

If you encounter issues:

1. Check the **Output** window in Visual Studio for specific error messages
2. Search the error message on the [JUCE Forum](https://forum.juce.com)
3. Check that all 8 source files are in the Source folder in Projucer
4. Make sure you selected "Release" and "x64" build configuration

**Congratulations on building your first VST synthesizer!** 🎉

The SID chip sound is iconic - you now have a working emulator that you can customize and expand. Have fun making those classic C64 sounds!
