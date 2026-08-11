#!/usr/bin/env bash
# Open a Faust block diagram SVG in the browser.
# Usage: ./Scripts/blockdiagram.sh GeometricOscillator
#        (from repo root, or pass path relative to Source/Audio/Faust without .dsp)
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT/Source/Audio/Faust"
NAME="${1%.dsp}"
if [[ -z "$NAME" || ! -f "${NAME}.dsp" ]]; then
  echo "Usage: $0 <dsp-stem>   (file must exist in Source/Audio/Faust/)" >&2
  exit 1
fi
faust "${NAME}.dsp" --svg -f 10000000
if command -v open >/dev/null 2>&1; then
  open -a "Google Chrome" "${NAME}-svg/process.svg" 2>/dev/null || open "${NAME}-svg/process.svg"
elif command -v xdg-open >/dev/null 2>&1; then
  xdg-open "${NAME}-svg/process.svg"
else
  echo "SVG written to Source/Audio/Faust/${NAME}-svg/process.svg"
fi
