#!/usr/bin/env bash
# Install factory presets from Resources/Presets into Nylon's preset directory.
# Matches wcas::file::getLocalPresetDirectory() / getGlobalPresetDirectory().
set -euo pipefail

PRODUCT_NAME="Nylon"
COMPANY="Wave Casual"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
SRC="${ROOT}/Resources/Presets"
GLOBAL=0

usage() {
    cat <<EOF
Usage: $(basename "$0") [--global] [--source DIR]

  Copy *.preset from Resources/Presets into Nylon's preset folder.

  --global   Install to the system-wide presets directory (may need sudo).
             Default: user presets directory.
  --source   Override source directory (default: <repo>/Resources/Presets).

Destinations (same as the plugin):
  macOS user:   ~/Library/Application Support/${COMPANY}/${PRODUCT_NAME}/Presets
  macOS global: /Library/Application Support/${COMPANY}/${PRODUCT_NAME}/Presets
  Windows user: %APPDATA%\\\\${COMPANY}\\\\${PRODUCT_NAME}\\\\Presets
  Linux user:   \${XDG_CONFIG_HOME:-~/.config}/${COMPANY}/${PRODUCT_NAME}/Presets
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --global) GLOBAL=1; shift ;;
        --source)
            SRC="$2"
            shift 2
            ;;
        -h|--help) usage; exit 0 ;;
        *)
            echo "Unknown option: $1" >&2
            usage >&2
            exit 1
            ;;
    esac
done

if [[ ! -d "$SRC" ]]; then
    echo "error: source directory not found: $SRC" >&2
    exit 1
fi

shopt -s nullglob
presets=("$SRC"/*.preset)
if [[ ${#presets[@]} -eq 0 ]]; then
    echo "error: no .preset files in $SRC" >&2
    exit 1
fi

dest_user() {
    case "$(uname -s)" in
        Darwin)
            echo "${HOME}/Library/Application Support/${COMPANY}/${PRODUCT_NAME}/Presets"
            ;;
        MINGW*|MSYS*|CYGWIN*)
            if [[ -z "${APPDATA:-}" ]]; then
                echo "error: APPDATA is not set" >&2
                exit 1
            fi
            echo "${APPDATA}/${COMPANY}/${PRODUCT_NAME}/Presets"
            ;;
        *)
            local base="${XDG_CONFIG_HOME:-${HOME}/.config}"
            echo "${base}/${COMPANY}/${PRODUCT_NAME}/Presets"
            ;;
    esac
}

dest_global() {
    case "$(uname -s)" in
        Darwin)
            echo "/Library/Application Support/${COMPANY}/${PRODUCT_NAME}/Presets"
            ;;
        MINGW*|MSYS*|CYGWIN*)
            local prog="${PROGRAMDATA:-/c/ProgramData}"
            echo "${prog}/${COMPANY}/${PRODUCT_NAME}/Presets"
            ;;
        *)
            echo "/usr/local/share/${COMPANY}/${PRODUCT_NAME}/Presets"
            ;;
    esac
}

if [[ "$GLOBAL" -eq 1 ]]; then
    DEST="$(dest_global)"
else
    DEST="$(dest_user)"
fi

mkdir -p "$DEST"
count=0
for f in "${presets[@]}"; do
    cp -f "$f" "$DEST/"
    count=$((count + 1))
done

echo "Installed ${count} preset(s)"
echo "  from: $SRC"
echo "  to:   $DEST"
echo "Reload Nylon (or rescan presets) in your host to pick them up."
