#!/usr/bin/env bash
# Re-run Faust generation when any .dsp changes (requires entr).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
find Source/Audio/Faust -name '*.dsp' | entr "$ROOT/Scripts/generate-all.sh"
