![Nylon](./header.jpg)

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

## Factory Presets
Some of the presets i could still get my hands on.

```bash
./Scripts/install-presets.sh
```

## Faust DSP

Production headers live in `Source/Audio/*Dsp.h` (generated from `Source/Audio/Faust/*.dsp` with Faust 2.85.9).

```bash
nix shell nixpkgs#faust              # or install faust any other way
./Scripts/generate-all.sh            # run all codegen
./Scripts/generate.sh Mix.dsp ...    # single file (+ faust flags)
./Scripts/blockdiagram.sh Mix        # SVG diagram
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

Unless otherwise stated, this project is licensed under **GPL-3.0-or-later** — see `LICENSE`.

Copyright (c) 2017-2026 Thomas Meerpohl, Joshua Peschke, Clemens Schmiegel.

### Third-party

| Component | Location | License |
|-----------|----------|---------|
| [JUCE](https://juce.com) | `Libraries/JUCE` (submodule) | AGPLv3 or commercial — see `Libraries/JUCE/LICENSE.md` |
| [nlohmann/json](https://github.com/nlohmann/json) | `Source/Modules/wcas_core/Json/json.hpp` | MIT |
| [dRowAudio](https://github.com/drowaudio/drowaudio) (`TriggeredScope`, `LockFreeFifo`) | `Source/Modules/…` | MIT |
| Faust architecture headers | `Source/Modules/wcas_audio/Audio/Faust/` | GPL-3.0 with linking exception |
| [DM Sans](https://github.com/googlefonts/dm-fonts) | `Resources/Layout/*.otf` | SIL OFL — see `Resources/Layout/OFL.txt` |
