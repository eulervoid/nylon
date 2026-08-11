#!/usr/bin/env bash
# Remove Nylon user settings (macOS / Linux / Windows paths as used by the plugin).
set -euo pipefail
COMPANY="Wave Casual"
PRODUCT="Nylon"

if [[ "$(uname -s)" == "Darwin" ]]; then
  rm -rf "$HOME/Library/Application Support/${COMPANY}/${PRODUCT}"
elif [[ "$(uname -s)" == "Linux" ]]; then
  rm -rf "${XDG_CONFIG_HOME:-$HOME/.config}/${COMPANY}/${PRODUCT}"
else
  # Git Bash / MSYS on Windows
  rm -rf "${APPDATA:-}/${COMPANY}/${PRODUCT}"
fi
echo "Cleared ${COMPANY}/${PRODUCT} user data (if present)."
