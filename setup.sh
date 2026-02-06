#!/bin/bash

ScriptDir=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

CONFIG=debug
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
    build_flatBuffer
    gd_build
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
    git submodule update --init --recursive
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
    # Build Godot in a different proccess to capture the terminal output
    cd $ScriptDir/dependencies/godot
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
    sub_proc scons_cf \
        "--config=force" \
        "--implicit-deps-changed" \
        "-j$JOBS" \
        "redirect_build_objects=no" \
        "werror=yes" \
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

build_flatBuffer(){
    if [ "$BUILD" = "false" ]; then
        return
    fi
    echo "Building flatbuffer ..."

    CMAKE_CONFIG=Release
    # Build the flatc binary for compiling the flatbuffer header
    mkdir -p $ScriptDir/dependencies/flatbuf/build/${CMAKE_CONFIG}
    cd $ScriptDir/dependencies/flatbuf/build/${CMAKE_CONFIG}
    cmake -S ../.. -B . -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=${CMAKE_CONFIG} || \
    cmake -S ../.. -B . -G "Visual Studio 17 2022" -DCMAKE_BUILD_TYPE=${CMAKE_CONFIG} || \
    exit $?
    make -j ${JOBS}

    # Run flatc compiler on the flatbuffer data file
    $ScriptDir/dependencies/flatbuf/build/Release/flatc \
        --cpp \
        -o $ScriptDir/src/language/generated/ \
        $ScriptDir/src/language/language.fbs

    echo "Finished building flatbuffer"
}

gd_build(){
    if [ "$BUILD" = "false" ]; then
        return
    fi
    # Build GDExtensions from the files in ./src
    cd $ScriptDir
    # Declare build_library=no to avoid rebuilding godot-cpp
    scons_cf \
        "--config=force" \
        "--implicit-deps-changed" \
        "-j$JOBS" \
        "build_library=yes" \
        "custom_api_file=$ScriptDir/gdextension_api/extension_api.json" \
        # "werror=yes" \

    # Link the built binaries
    gd_link
}

gd_link(){
    # Create symlink from the GDExtension binary to the godot project
    mkdir -p $ScriptDir/godot_project/symlink/export/
    (ln -sf $ScriptDir/resources $ScriptDir/godot_project/) || exit $?
    (ln -sf $ScriptDir/bin/* $ScriptDir/godot_project/symlink/) || exit $?
    (ln -sf $ScriptDir/dependencies/godot/bin/*.template_* $ScriptDir/godot_project/symlink/export/) || exit $?
}

gd_export(){
    # Export resources
    mkdir -p $ScriptDir/godot_project/export/linux/
    mkdir -p $ScriptDir/godot_project/export/Windows/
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

scons_cf(){
    case "$CONFIG" in
        debug | editor ) (scons target=template_debug debug_symbols=yes -j$JOBS "$@" ) || exit $? ;;
        release        ) (scons target=template_release -j$JOBS "$@" ) || exit $? ;;
        * ) echo "Invalid build config" ; exit 1 ;;
    esac
}

main "$@"