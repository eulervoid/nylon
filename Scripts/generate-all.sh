#!/usr/bin/env bash
# Regenerate all production Faust DSP headers.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
GEN="$ROOT/Scripts/generate.sh"

"$GEN" GeometricOscillator.dsp -vec -lv 0 -vs 32 -clang -light
"$GEN" SuperChorus.dsp -vec -lv 0 -vs 32 -g -clang -light
"$GEN" Mix.dsp -vec -lv 0 -vs 256 -clang -light
"$GEN" LadderFilter.dsp -vec -lv 0 -vs 64 -g -clang -light
"$GEN" Modulators.dsp -vec -lv 0 -vs 8 -g -clang -light
"$GEN" CFBDelay.dsp -vec -lv 0 -vs 8 -g -clang -light
"$GEN" AmpA.dsp -vec -lv 0 -vs 64 -clang -light
"$GEN" AmpB.dsp -vec -lv 0 -vs 64 -clang -light
