#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

CONFIG=Debug
ENGINE=false
DUMP=false
BUILD=false
RUN=false
JOBS=1

SHORT_OPTS=\
c:\
e\
d\
b\
r\
a\
j:
LONG_OPTS=\
config:,\
engine,\
dump,\
build,\
run,\
all,\
jobs:

main(){
    parse "$@"
    choices
    submodule
    gd_build_engine
    gd_build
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
            -e | --engine ) ENGINE=true; shift ;;
            -d | --dump )   DUMP=true; shift ;;
            -b | --build )  BUILD=true; shift ;;
            -r | --run )    RUN=true; shift ;;
            -a | --all )    ENGINE=true; BUILD=true; RUN=true; shift ;;
            -j | --jobs )   JOBS="$2"; shift 2 ;;
            -- ) shift; break ;;
            * ) break ;;
        esac
    done
}

choices(){
    echo "================="
    echo "CONFIG:   $CONFIG"
    echo "ENGINE:   $ENGINE"
    echo "DUMP:     $DUMP"
    echo "BUILD:    $BUILD"
    echo "RUN:      $RUN"
    echo "JOBS:     $JOBS"
    echo "================="
}

submodule(){
    cd $ScriptDir
    # git submodule update --init --recursive
}

build(){
    local FOLDER=$1
    shift

    cd "$FOLDER"
    mkdir -p "build/$CONFIG"
    echo "Building $FOLDER ..."
    (cmake -S . -B "./build/$CONFIG" -DCMAKE_BUILD_TYPE=$CONFIG $@) || exit $?
    (cmake --build "./build/$CONFIG" --config $CONFIG -j $JOBS) || exit $?
    echo "Finished building $FOLDER"
}

gd_build_engine(){
    if [ "$ENGINE" = "false" ]; then
        return
    fi
    # Build Godot in a different proccess to capture the terminal output
    cd $ScriptDir/dependencies/godot
    OUTPUT=$(scons \
        "redirect_build_objects=no" \
        "werror=yes" \
        2>&1 | tee /dev/tty)
    # Get the original exit code of scons
    RET=${PIPESTATUS[0]}
    # Exit if scons failed
    if [[ $RET -ne 0 ]]; then
        echo "Build failed (exit code $RET)"
        exit $RET
    fi

    if [ "$DUMP" = "false" ]; then
        return
    fi
    # Check if need to dump extention API again
    if echo "$OUTPUT" | grep -q "is up to date"; then
        echo "Godot Engine is up-to-date, no rebuild/redump needed."
    else
        # Dump extension API from newly built engine
        echo "Godot Engine was rebuilt, dumping extension API again."
        mkdir $ScriptDir/gdextension_api
        cd $ScriptDir/gdextension_api
        (bash $ScriptDir/godot.sh \
            --dump-extension-api \
            # --dump-gdextension-interface \
            ) || exit $?
    fi

    # Build godot-cpp's static lib
    # cd $ScriptDir/dependencies/godot-cpp
    # (scons_cf \
    #     "custom_api_file=$ScriptDir/gdextension_api/extension_api.json" \
    #     # "werror=yes" \
    #     # "SCONS_CACHE=$ScriptDir/dependencies/godot-cpp/.scons_cache/" \
    #     ) || exit $?
}

gd_build(){
    if [ "$BUILD" = "false" ]; then
        return
    fi
    # Build GDExtensions from the files in ./src
    cd $ScriptDir
    # Declare build_library=no to avoid rebuilding godot-cpp
    scons_cf \
        "build_library=yes" \
        "custom_api_file=$ScriptDir/gdextension_api/extension_api.json" \
        # "werror=yes" \

    # Link the built binaries
    gd_link
}

gd_link(){
    # Create symlink from the GDExtension binary to the godot project
    mkdir -p $ScriptDir/godot_project/symlink/
    (ln -sf $ScriptDir/bin/* $ScriptDir/godot_project/symlink/) || exit $?
}

gd_run(){
    if [ "$RUN" = "false" ]; then
        return
    fi
    (bash $ScriptDir/godot.sh "$ScriptDir/godot_project/project.godot") || exit $?
}

scons_cf(){
    case "$CONFIG" in
        Debug   ) (scons target=template_debug debug_symbols=yes "$@" -j$JOBS) || exit $? ;;
        Release ) (scons target=template_release "$@" -j$JOBS) || exit $? ;;
        * ) (scons) || exit $? ;;
    esac
}

main "$@"