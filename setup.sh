#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

CONFIG=debug
SCONS_CONFIG=target_debug
CMAKE_CONFIG=Debug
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
    set_config
    choices
    gd_build_engine
    # build Release $ScriptDir/dependencies/flatbuf build
    # gd_build
    # build $CMAKE_CONFIG $ScriptDir/dependencies/godot-cpp cmake-build
    build $CMAKE_CONFIG $ScriptDir build
    gd_link
    gd_export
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
    echo "OS:               $OSTYPE"
    echo "CONFIG:           $CONFIG"
    echo "SCONS_CONFIG:     $SCONS_CONFIG"
    echo "CMAKE_CONFIG:     $CMAKE_CONFIG"
    echo "ENGINE:           $ENGINE"
    echo "DUMP:             $DUMP"
    echo "BUILD:            $BUILD"
    echo "RUN:              $RUN"
    echo "JOBS:             $JOBS"
    echo "================="
}

sub_proc(){
    CMD=("$@")

    # Convert array → shell-safe string for script -c
    CMD_STR="$(printf '%q ' "${CMD[@]}")"
    echo "Running command: ($CMD_STR)"

    # Run command in a different proccess to capture the terminal output
    OUTPUT=$("${CMD[@]}" 2>&1 | tee /dev/tty)
    # Get the original exit code of command
    RET=${PIPESTATUS[0]}
    # Exit on failure
    if [[ $RET -ne 0 ]]; then
        echo "Build failed (exit code $RET)"
        exit $RET
    fi

}

gd_build_engine(){
    if [ "$ENGINE" = "false" ]; then
        return
    fi
    mkdir -p $ScriptDir/dependencies/godot
    git clone https://github.com/knn217/godot.git \
        -b Return-raw-keyboard-ID-on-Windows \
        $ScriptDir/dependencies/godot
    # Build Godot in a different proccess to capture the terminal output
    cd $ScriptDir/dependencies/godot
    if [[ "$OSTYPE" == "msys" ]]; then
        echo "MSYS on Windows detected"
        python misc/scripts/install_d3d12_sdk_windows.py
    fi
    ENGINE_CAHCE_DIR="$ScriptDir/cache/engine/editor"
    mkdir -p $ENGINE_CAHCE_DIR
    sub_proc scons \
        "--config=force" \
        "--implicit-deps-changed" \
        "-j$JOBS" \
        "redirect_build_objects=no" \
        "werror=yes" \
        "target=editor" \
        "production=yes" \
        "disable_path_overrides=no" \
        "cache_path=$ENGINE_CAHCE_DIR" \
        "cache_limit=2048"  # limit cache to 2GB

    TEMPLATE_CAHCE_DIR="$ScriptDir/cache/engine/$CONFIG"
    mkdir -p $TEMPLATE_CAHCE_DIR
    sub_proc scons \
        "--config=force" \
        "--implicit-deps-changed" \
        "-j$JOBS" \
        "redirect_build_objects=no" \
        "werror=yes" \
        "target=$SCONS_CONFIG" \
        "disable_path_overrides=no" \
        "cache_path=$TEMPLATE_CAHCE_DIR" \
        "cache_limit=2048"  # limit cache to 2GB

    if [ "$DUMP" = "false" ]; then
        return
    fi
    # Check if need to dump extention API again
    if [[ "$OUTPUT" == *"is up to date"* && -f "$ScriptDir/gdextension_api/extension_api.json" ]]; then
        echo "Godot Engine is up-to-date, no rebuild/redump needed."
    else
        # Dump extension API from newly built engine
        echo "Godot Engine was rebuilt, dumping extension API again."
        mkdir -p $ScriptDir/gdextension_api
        cd $ScriptDir/gdextension_api
        (bash $ScriptDir/godot.sh \
            --dump-extension-api \
            # --dump-gdextension-interface \
            ) || exit $?
    fi
}

build(){
    if [ "$BUILD" = "false" ]; then
        return
    fi
    local CMAKE_CONFIG="$1"
    local CMAKE_DIR="$2"
    local BUILD_DIR="$3"
    echo "Building ${CMAKE_CONFIG} at ${CMAKE_DIR} ..."

    mkdir -p $CMAKE_DIR/$BUILD_DIR/${CMAKE_CONFIG}
    cd $CMAKE_DIR/$BUILD_DIR/${CMAKE_CONFIG}
    local COMMON_SETTINGS=(
        -S ../.. 
        -B . 
        # --log-level=VERBOSE 
        # --trace-expand 
        -DCMAKE_BUILD_TYPE=${CMAKE_CONFIG}
    )
    cmake "${COMMON_SETTINGS[@]}" || exit $?
    cmake --build ./ --parallel ${JOBS}

    echo "Finished building ${CMAKE_CONFIG} at ${CMAKE_DIR}"
}

gd_build(){
    if [ "$BUILD" = "false" ]; then
        return
    fi
    # Build GDExtensions from the files in ./src
    cd $ScriptDir
    # Declare build_library=no to avoid rebuilding godot-cpp
    scons \
        "--config=force" \
        "--implicit-deps-changed" \
        "-j$JOBS" \
        "build_library=yes" \
        "target=$SCONS_CONFIG" \
        "custom_api_file=$ScriptDir/gdextension_api/extension_api.json" \
        # "werror=yes" \

    # Link the built binaries
    gd_link
}

gd_link(){
    # Create symlink from the GDExtension binary to the godot project
    mkdir -p $ScriptDir/godot_project/symlink/export/
    (ln -sf $ScriptDir/*.gdextension $ScriptDir/godot_project/symlink/) || exit $?
    (ln -sf $ScriptDir/build/$CMAKE_CONFIG/lib/* $ScriptDir/godot_project/symlink/) || exit $?
    (ln -sf $ScriptDir/dependencies/godot/bin/*.template_* $ScriptDir/godot_project/symlink/export/) || exit $?
}

gd_export(){
    # Export resources
    mkdir -p $ScriptDir/godot_project/export/linux/
    mkdir -p $ScriptDir/godot_project/export/Windows/
    (cp -rf $ScriptDir/resources $ScriptDir/godot_project/) || exit $?
    (cp -rf $ScriptDir/resources $ScriptDir/godot_project/export/linux/) || exit $?
    (cp -rf $ScriptDir/resources $ScriptDir/godot_project/export/Windows/) || exit $?
}

gd_run(){
    if [ "$RUN" = "false" ]; then
        return
    fi
    local PATTERNS
    case "$CONFIG" in
        debug) PATTERNS=(
            "$ScriptDir/dependencies/godot/bin/godot."*.template_debug.x86_64
            "$ScriptDir/dependencies/godot/bin/godot."*.template_debug.x86_64.exe
        );;
        release) PATTERNS=(
            "$ScriptDir/dependencies/godot/bin/godot."*.template_release.x86_64
            "$ScriptDir/dependencies/godot/bin/godot."*.template_release.x86_64.exe
        );;
        editor) PATTERNS=(
            "$ScriptDir/dependencies/godot/bin/godot."*.editor.x86_64
            "$ScriptDir/dependencies/godot/bin/godot."*.editor.x86_64.exe
        );;
        *) return;;
    esac

    local GODOT=""
    for bin in "${PATTERNS[@]}"; do
        if [ -f "$bin" ]; then
            GODOT="$bin"
            break
        fi
    done

    ($GODOT \
        "$ScriptDir/godot_project/project.godot" \
        # --verbose \
        ) || exit $?
}

set_config(){
    case "$CONFIG" in
        debug | editor ) CMAKE_CONFIG=Debug  ; SCONS_CONFIG=template_debug  ;;
        release        ) CMAKE_CONFIG=Release; SCONS_CONFIG=template_release;;
        * ) echo "Invalid build config" ; exit 1 ;;
    esac
}


main "$@"