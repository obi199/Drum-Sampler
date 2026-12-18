# Drum Sampler DS-01

A professional 16-pad drum sampler plugin  built with the JUCE framework. Load individual audio samples for each pad with per-sample ADSR envelope, pitch control, 3-band EQ, filtering, and time offset adjustments.

## Features

- **16 Independent Drum Pads** — Standard MIDI drum mapping (notes 36–51)
- **Per-Pad Controls**:
    - ADSR Envelope with velocity modulation
    - Pitch/Detune (−24 to +24 semitones)
    - 3-Band EQ: Low shelf (100 Hz), Mid peak (1 kHz), High shelf (8 kHz) — ±12 dB
    - Lowpass and Highpass filters with velocity control
    - Sample start/end offset with visual feedback
    - Fade envelope with draggable handles
- **Drum Kit Save/Load** — Save and restore entire kits (samples + all parameters) to `.drumkit` files
- **DAW Preset Support** — Sample paths saved/restored with DAW project (VST3/AU)
- **Multi-Output Support** — Route each pad to individual output buses
- **Drag & Drop** — Load samples from file explorer or drag between pads
- **Real-Time Parameter Updates** — All parameters respond immediately
- **Professional UI**:
    - Waveform display with thumbnail
    - Interactive ADSR envelope overlay
    - Custom slider with gradient styling
    - MPC-style grid layout

## Build Instructions

### Prerequisites
- CMake 3.22 or higher
- C++17 compiler (GCC 9+, Clang 10+, or MSVC 2019+)
- JUCE framework (included as submodule)
- Linux: ALSA, X11 development libraries
    ```bash
    sudo apt-get install libasound2-dev libx11-dev libxinerama-dev libxrandr-dev libxcursor-dev
    ```

### Build Steps

1. **Clone with submodules:**
    ```bash
    git clone --recursive https://github.com/obi199/Drum-Sampler.git
    cd Drum-Sampler
    ```

2. **Create build directory:**
    ```bash
    mkdir build && cd build
    ```

3. **Configure and build:**
    ```bash
    cmake .. -DCMAKE_BUILD_TYPE=Release
    cmake --build . --config Release
    ```

4. **Output:**
    - Standalone: `Juce_Drum_Sampler_artefacts/Standalone/DS-01`
    - VST3: `Juce_Drum_Sampler_artefacts/VST3/DS-01.vst3`
    - AU: `Juce_Drum_Sampler_artefacts/AU/DS-01.component`

## Project Structure

```
Drum-Sampler/
├── CMakeLists.txt                   # CMake build configuration
├── README.md                        # This file
├── JUCE/                            # JUCE framework (submodule)
└── source/
    ├── PluginProcessor.h/.cpp       # Audio processor & parameter management
    ├── PluginEditor.h/.cpp          # GUI editor & UI layout
    ├── CustomSamplerVoice.h         # Custom synthesizer voice & sound
    ├── DragAndDropButton.h/.cpp     # Drag & drop UI component
    ├── sliderController.h/.cpp      # Custom slider with styling
    └── waveFormEditor.h/.cpp        # Waveform display & envelope overlay
```

## Architecture

### Audio Processing Pipeline
1. **MIDI Input** → Routed to Synthesiser
2. **CustomSamplerVoice** → Renders audio with:
    - Sample-rate conversion
    - Start/end offset
    - ADSR envelope with fade
    - Lowpass/Highpass filtering
    - 3-band EQ (Low shelf / Mid peak / High shelf)
3. **Multi-Output Buffer** → Individual channels per pad
4. **Output Buses** → Main mix + 16 individual pad outputs

### Parameter System
- **AudioProcessorValueTreeState** manages all parameters
- 18 parameters per pad × 16 pads = **288 total parameters**
- Real-time parameter updates with automatic ADSR recomputation
- Per-pad parameter suffixes ("GAIN", "GAIN2", "GAIN3", etc.)

### Drum Kit Persistence
- `.drumkit` files store all sample paths + APVTS state as XML
- DAW `getStateInformation` / `setStateInformation` also includes sample paths
- Backwards-compatible with older presets (APVTS-only format)

## Usage

### Loading Samples
1. **Drag & Drop**: Drag audio files from file explorer onto a pad button
2. **Right-Click**: Right-click pad → "Load Sample..."
3. **Pad-to-Pad**: Drag a sample between pads to move it

### Saving & Loading Kits
- **Save Kit** (green button, top-right): Saves all 16 pads + parameters to a `.drumkit` file
- **Load Kit** (blue button, top-right): Loads a `.drumkit` file, restoring samples and all parameters

### Adjusting Parameters
- **Gain**: Volume (dB)
- **Attack**: Time to peak volume
- **Detune**: Pitch shift in semitones
- **EQ Lo / Mid / Hi**: Shelf/peak boosts or cuts per frequency band
- **Lowpass/Highpass**: Filter cutoff frequencies
- **Vel→Attack/Vel→LP**: Velocity modulation amount
- **Start/End Offset**: Sample trim points (visual handles on waveform)
- **Fade**: Envelope curve from sustain to silence

### Playing Samples
- **Pad Buttons**: Click to trigger
- **MIDI In**: Send MIDI notes 36–51 to trigger pads
- **Host Integration**: Use as VST3/AU in DAW with MIDI routing

## Technical Details

### Memory Management
- Automatic memory cleanup with `unique_ptr` for audio readers
- JUCE handles lifetime of synthesizer voices
- No manual delete calls

### Thread Safety
- Audio thread runs `processBlock()` with real-time constraints
- UI thread updates parameters via APVTS
- Parameter changes queued safely to audio thread

### Performance
- 16 maximum simultaneous voices
- Per-voice IIR filters (lowpass/highpass + 3-band EQ)
- Linear interpolation for pitch-shifted samples
- Efficient multi-output routing

## Known Limitations

- Maximum 10-second sample length per pad (configurable via `DEFAULT_SAMPLE_MAX_LENGTH`)
- Polyphony fixed at 16 voices max
- No MIDI learn/automation
- Sample paths stored as absolute — moving sample files will break kit references

## Future Enhancements

- [ ] Undo/Redo support
- [ ] Sidechain filter for ducking
- [ ] Reverse sample option
- [ ] Loop mode
- [ ] MIDI CC learn
- [ ] Waveform zoom/scroll
- [ ] Relative sample paths in .drumkit files

## Contributing

Contributions welcome! Please follow the existing code style:
- Use JUCE naming conventions (camelCase for variables, PascalCase for classes)
- Add documentation to public methods
- Test on Windows/macOS/Linux

## License

This project is provided as-is for educational and personal use.

## Requirements Summary

**Minimum Audio Buffer Size**: 64 samples  
**Recommended Buffer Size**: 512–2048 samples  
**CPU Load**: ~5–15% (idle), ~20–40% (16 voices with filters + EQ)  
**Memory**: ~50MB base + ~10MB per concurrent pad activity

## Troubleshooting

**"Cannot read audio file"**
- Ensure file is valid WAV/MP3 with supported sample rate (44.1kHz – 192kHz)
- Check file permissions

**"Audio glitches/clicks"**
- Increase buffer size in host
- Close other CPU-intensive applications
- Check DPC latency on Windows

**"Parameters not updating"**
- Ensure audio thread isn't blocked
- Restart plugin instance
- Check host APVTS synchronization

**"Samples missing after loading kit"**
- Sample files have been moved or deleted — re-load each pad manually
- Ensure all sample files are on an accessible drive

---

For issues, feature requests, or questions, please open an issue on GitHub.