#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

main(){
    submodule
    cf="Debug"
    # Build SDL3 as static lib
    build "$ScriptDir/dependencies/sdl3" $cf \
        -DSDL_STATIC=ON \
        -DSDL_SHARED=OFF \
        -DCMAKE_POSITION_INDEPENDENT_CODE=ON
    gd_dump
    gd_build
    gd_link
    bash $ScriptDir/godot.sh "$ScriptDir/godot_project/project.godot"
}

submodule(){
    cd $ScriptDir
    git submodule update --init --recursive
}

build(){
    local folder=$1
    local config=$2

    cd "$folder"
    mkdir -p "build/$config"
    echo "Building $folder ..."
    cmake -S . -B "./build/$config" -DCMAKE_BUILD_TYPE=$config $@
    cmake --build "./build/$config" --config $config || exit $?
    echo "Finished building $folder"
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
    scons target=template_debug debug_symbols=yes platform=linux -j4
}

gd_link(){
    # Create symlink from the GDExtension binary to the godot project
    mkdir -p $ScriptDir/godot_project/symlink/
    ln -sf $ScriptDir/bin/* $ScriptDir/godot_project/symlink/
}

main