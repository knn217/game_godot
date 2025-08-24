@echo off
SETLOCAL

set ScriptDir=%~dp0
set ScriptDir=%ScriptDir:~0,-1%
set GENERATOR="Visual Studio 17 2022"
set PLATFORM=x64

set CMAKE_BIN_x86="C:\Program Files (x86)\CMake\bin\cmake.exe"
set CMAKE_BIN_x64="C:\Program Files\CMake\bin\cmake.exe"
IF EXIST %CMAKE_BIN_x64% (
    echo CMake 64-bit detected
    set CMAKE_BIN=%CMAKE_BIN_x64%
) ELSE (
    IF EXIST %CMAKE_BIN_x86% (
        echo CMake 32-bit detected
        set CMAKE_BIN=%CMAKE_BIN_x86%
    ) ELSE (
        echo Cannot detect either %CMAKE_BIN_x86% or
        echo %CMAKE_BIN_x64% make sure CMake is installed
        EXIT /B 1
    )
)
echo Using CMake at %CMAKE_BIN%

:main
    call :submodule
    set cf="Debug"
    :: Build SDL3 as static lib
    :: set DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded to get DEFAULTLIB:LIBCMT, instead of MSVCRTD
    call :build "%ScriptDir%\dependencies\SDL3" %cf% ^
        -DSDL_STATIC=ON ^
        -DSDL_SHARED=OFF ^
        -DCMAKE_POSITION_INDEPENDENT_CODE=ON ^
        -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded
    call :gd_dump
    call :gd_build
    call :gd_link
    call "%ScriptDir%\godot.bat" "%ScriptDir%\godot_project\project.godot"
goto:eof

:submodule
    cd "%ScriptDir%"
    git submodule update --init --recursive
goto:eof

:build
    set folder=%1
    set config=%2

    cd "%folder%"
    mkdir build
    echo "Building %folder% ..."
    %CMAKE_BIN% -G %GENERATOR% -A %PLATFORM% -S . -B ./build -DCMAKE_BUILD_TYPE=%config% %*
    %CMAKE_BIN% --build ./build --config=%config%
    :: %CMAKE_BIN% --build ./build --target install --config %config%
    echo "Finished building %folder%"
goto:eof

:gd_dump
    :: Dump godot extension
    mkdir "%ScriptDir%\gdextension_api"
    cd "%ScriptDir%\gdextension_api"
    call "%ScriptDir%\godot.bat" --dump-extension-api
goto:eof

:gd_build
    :: Build GDExtensions from the files in ./src
    cd "%ScriptDir%"
    :: Install scons with pip and add to environment variable first
    scons target=template_debug debug_symbols=yes platform=windows -j4
goto:eof

:gd_link
    :: Create symlink from the GDExtension binary to the godot project
    mkdir "%ScriptDir%\godot_project\symlink\"
    copy /Y "%ScriptDir%\bin\*" "%ScriptDir%\godot_project\symlink\"
goto:eof

call :main
pause
exit