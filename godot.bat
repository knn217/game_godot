@echo off
SETLOCAL

set ScriptDir=%~dp0
set ScriptDir=%ScriptDir:~0,-1%

:: Check this link if .NET is not installed (for snap Godot)
:: https://learn.microsoft.com/en-us/dotnet/core/install/linux-ubuntu-install?tabs=dotnet8&pivots=os-linux-ubuntu-2504
set GODOT_BIN="C:\Program Files (x86)\Steam\steamapps\common\Godot Engine\godot.windows.opt.tools.64"
echo "Using Godot at %GODOT_BIN%"

:: Run Godot with passed arguments
%GODOT_BIN% %*
