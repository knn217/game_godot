#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# Dump godot extension
mkdir $ScriptDir/gdextension_api
cd $ScriptDir/gdextension_api
bash $ScriptDir/godot.sh --dump-extension-api

# Build GDExtensions from the files in ./src
cd $ScriptDir
scons platform=linux

#  Create symlink from the GDExtension binary to the godot project
ln -s $ScriptDir/bin $ScriptDir/godot_project/symlink
ln -s $ScriptDir/gdexample.gdextension $ScriptDir/godot_project/symlink