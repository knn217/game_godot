#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# List of possible Godot binary locations
GODOT_BINARIES=(
    "$ScriptDir/dependencies/godot/bin/godot.linuxbsd.editor.x86_64"
    "$ScriptDir/dependencies/godot/bin/godot.windows.editor.x86_64.exe"
    "/snap/godot-4/8/Godot_v4.4-stable_mono_linux.x86_64"
    "$HOME/snap/steam/common/.local/share/Steam/steamapps/common/Godot Engine/godot.x11.opt.tools.64"
    "C:/Program Files (x86)/Steam/steamapps/common/Godot Engine/godot.windows.opt.tools.64"
)

# Find the first available binary
for BIN in "${GODOT_BINARIES[@]}"; do
    if [ -x "$BIN" ]; then
        GODOT_BIN="$BIN"
        break
    fi
done

# If no binary was found, exit with error
if [ -z "$GODOT_BIN" ]; then
    echo "Error: No working Godot binary found in known locations."
    exit 1
fi

echo "Using Godot at $GODOT_BIN"

# Run Godot with passed arguments
"$GODOT_BIN" "$@"
