#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

CONFIG=Release
DUMP=false
ENGINE=false
BUILD=false
RUN=false
JOBS=1

SHORT_OPTS=\
c:\
d\
e\
b\
r\
a\
j:
LONG_OPTS=\
config:,\
dump,\
engine,\
build,\
run,\
all,\
jobs:

main(){
    parse "$@"
    choices
    submodule
    gd_dump
    gd_build_engine
    gd_build
    gd_link
    gd_run
    choices
}

parse(){
    local TEMP=$(getopt \
        -o "$SHORT_OPTS" \
        --long "$LONG_OPTS" \
        -n 'setup' -- "$@")

    if [ $? != 0 ] ; then echo "Terminating..." >&2 ; exit 1 ; fi

    # Note the quotes around '$TEMP': they are essential!
    eval set -- "$TEMP"
    echo "$@"

    while true; do
        case "$1" in
            -c | --config ) CONFIG="$2"; shift 2 ;;
            -d | --dump )   DUMP=true; shift ;;
            -e | --engine ) ENGINE=true; shift ;;
            -b | --build )  BUILD=true; shift ;;
            -r | --run )    RUN=true; shift ;;
            -a | --all )    DUMP=true; ENGINE=true; BUILD=true; RUN=true; shift ;;
            -j | --jobs )   JOBS="$2"; shift 2 ;;
            -- ) shift; break ;;
            * ) break ;;
        esac
    done
}

choices(){
    echo "================="
    echo "CONFIG:   $CONFIG"
    echo "DUMP:     $DUMP"
    echo "ENGINE:   $ENGINE"
    echo "BUILD:    $BUILD"
    echo "RUN:      $RUN"
    echo "JOBS:     $JOBS"
    echo "================="
}

submodule(){
    cd $ScriptDir
    git submodule update --init --recursive
}

build(){
    local folder=$1

    cd "$folder"
    mkdir -p "build/$CONFIG"
    echo "Building $folder ..."
    cmake -S . -B "./build/$CONFIG" -DCMAKE_BUILD_TYPE=$CONFIG $@
    cmake --build "./build/$CONFIG" --CONFIG $CONFIG || exit $?
    echo "Finished building $folder"
}

gd_dump(){
    if [ "$DUMP" = "false" ]; then
        return
    fi
    # Dump godot extension
    mkdir $ScriptDir/gdextension_api
    cd $ScriptDir/gdextension_api
    bash $ScriptDir/godot.sh --dump-extension-api
}

gd_build_engine(){
    if [ "$ENGINE" = "false" ]; then
        return
    fi
    # Build GDExtensions from the files in ./src
    cd $ScriptDir/dependencies/godot
    scons
}

gd_build(){
    if [ "$BUILD" = "false" ]; then
        return
    fi
    # Build GDExtensions from the files in ./src
    cd $ScriptDir
    scons_cf custom_api_file=$ScriptDir/gdextension_api/extension_api.json
}

gd_link(){
    if [ "$BUILD" = "false" ]; then
        return
    fi
    # Create symlink from the GDExtension binary to the godot project
    mkdir -p $ScriptDir/godot_project/symlink/
    ln -sf $ScriptDir/bin/* $ScriptDir/godot_project/symlink/
}

gd_run(){
    if [ "$RUN" = "false" ]; then
        return
    fi
    bash $ScriptDir/godot.sh "$ScriptDir/godot_project/project.godot"
}

scons_cf(){
    case "$CONFIG" in
        d|D|debug|Debug ) scons target=template_debug debug_symbols=yes "$@" -j$JOBS ;;
        r|R|release|Release ) scons target=template_release "$@" -j$JOBS ;;
        m|M|minsize|Minsize ) scons target=template_release "$@" -j$JOBS ;; # Currently no template for minsize yet
        * ) scons ;;
    esac
}

main "$@"