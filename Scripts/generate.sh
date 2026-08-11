#!/usr/bin/env bash
# Generate a Faust DSP header into Source/Audio/
# Usage: ./Scripts/generate.sh File.dsp [faust flags...]
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

FILE="${1:-}"
if [[ -z "$FILE" ]]; then
  echo "Usage: $0 File.dsp [faust flags...]" >&2
  exit 1
fi
shift || true

BASENAME="${FILE##*/}"
EXTENSION="${BASENAME##*.}"
STEM="${BASENAME%.*}"
CNAME="${STEM}Dsp"

if [[ "$EXTENSION" != "dsp" ]]; then
  echo "First argument must be a .dsp file" >&2
  exit 1
fi

DSP="Source/Audio/Faust/${BASENAME}"
if [[ ! -f "$DSP" ]]; then
  echo "Missing DSP: $DSP" >&2
  exit 1
fi

echo "[Generating ${CNAME}.h]"
faust "$DSP" --class-name "$CNAME" -o "Source/Audio/${CNAME}.h" "$@"
