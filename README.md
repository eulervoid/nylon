# Nylon

A synthesizer plug-in generating sound from cyclic bezier paths with some subtractive synthesis and a sprinkle of FM.
We developed this plugin at Wave Casual, which unfortunately closed down soon after.
I removed all the cloud and license locking features, replaced the proprietary fonts, and upgraded to the latest version of JUCE.
Feel free to use it in any way you please.

This was our first major software project fresh out of university and i probably won't be able to put much more
effort into it, but i'm open to accepting pull requests if there is interest in improving it.

To anyone who bought nylon back in the day: thank you, and sorry it took so long to release this version.

## Requirements

- CMake 3.22+
- C++17 toolchain (Xcode / VS2022 / g++7+)
- JUCE 9.0.1 (git submodule under `Libraries/JUCE`)
- Optional: [Faust](https://faust.grame.fr/) 2.85+ to regenerate DSP headers (`nix shell nixpkgs#faust` or Homebrew)

## Build

```bash
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release -j
```

Artefacts land in `build/Nylon_artefacts/`.

Formats: **AU**, **VST3**, **Standalone**.

## Factory presets

```bash
./Scripts/install-presets.sh
```

## Faust DSP

Production headers live in `Source/Audio/*Dsp.h` (generated from `Source/Audio/Faust/*.dsp` with Faust 2.85.9).

```bash
nix shell nixpkgs#faust -c ./Scripts/generate-all.sh   # or faust on PATH
./Scripts/generate.sh Mix.dsp …    # single file (+ faust flags)
./Scripts/watch-faust-dsp.sh       # requires entr
./Scripts/blockdiagram.sh Mix      # SVG diagram
```

## Layout

```
Source/
  PluginProcessor.* / PluginEditor.*
  Controller/
  Audio/          # Faust-generated DSP headers
  Modules/
    wcas_core/    # utilities, JSON helpers
    wcas_state/   # parameters, presets, undo
    wcas_audio/   # Faust graph, MPE synth
    wcas_layout/  # JSON UI + LookAndFeel
Scripts/          # build/dev helpers
Libraries/JUCE/
Resources/        # layout, icons, fonts, factory presets
```

Optional live layout reload: define `NYLON_LAYOUT_DEV=1`.

## License

GPL-3.0-or-later — see `LICENSE`.

Copyright (c) 2017-2026 Thomas Meerpohl, Joshua Peschke, Clemens Schmiegel.

UI font is DM Sans (SIL OFL) under `Resources/Layout/OFL.txt`. This project uses [JUCE](https://juce.com) (AGPLv3 or commercial); see `Libraries/JUCE/LICENSE.md`.
