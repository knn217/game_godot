#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

main(){
    gd_dump
    gd_build
    gd_link
}

gd_dump(){
    # Dump godot extension
    mkdir $ScriptDir/gdextension_api
    cd $ScriptDir/gdextension_api
    bash $ScriptDir/godot.sh --dump-extension-api
}

gd_build(){
    # Build GDExtensions from the files in ./src
    cd $ScriptDir
    scons platform=linux -j4
}

gd_link(){
    # Create symlink from the GDExtension binary to the godot project
    mkdir -p $ScriptDir/godot_project/symlink/
    ln -sf $ScriptDir/bin/* $ScriptDir/godot_project/symlink/
}

main