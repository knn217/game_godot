#!/bin/bash

currentDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

# Dump godot extension
mkdir $currentDir/gdextension_api
cd $currentDir/gdextension_api
bash $currentDir/godot.sh --dump-extension-api

# Build GDExtensions from the files in ./src
cd $currentDir
scons platform=linux