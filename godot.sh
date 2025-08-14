#!/bin/bash

currentDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# Check this link if .NET is not installed (for snap Godot)
# https://learn.microsoft.com/en-us/dotnet/core/install/linux-ubuntu-install?tabs=dotnet8&pivots=os-linux-ubuntu-2504
GODOT_BIN="/snap/godot-4/8/Godot_v4.4-stable_mono_linux.x86_64"
if ! command -v $GODOT_BIN &> /dev/null; then
    # Fallback to Steam's Godot
    GODOT_BIN="$HOME/snap/steam/common/.local/share/Steam/steamapps/common/Godot Engine/godot.x11.opt.tools.64"
fi
echo "Using Godot at $GODOT_BIN"

# Run Blender with passed arguments
"$GODOT_BIN" "$@"
