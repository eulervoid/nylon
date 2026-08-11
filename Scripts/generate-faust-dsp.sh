#!/usr/bin/env bash
# Generate headers for every .dsp under Source/Audio/Faust/ (except experimental extras).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

SKIP='^(AmpEnvA|GeometricOscillatorBuffered|GeometricOscillatorForward)\.dsp$'

for file in Source/Audio/Faust/*.dsp; do
  base="$(basename "$file")"
  if [[ "$base" =~ $SKIP ]]; then
    continue
  fi
  Scripts/generate.sh "$base" -vec -lv 0 -vs 32 -clang -light
done
