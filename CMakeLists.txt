cmake_minimum_required(VERSION 3.13)

# Setup settings
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_SKIP_RPATH TRUE)  # Prevents CMake from setting any RPATH
# Setup paths **NOTE: CMAKE_SOURCE_DIR always refer to the top level CMakeLists.txt
set(dep_godot_cpp   ${CMAKE_SOURCE_DIR}/dependencies/godot-cpp)
set(dep_glaze       ${CMAKE_SOURCE_DIR}/dependencies/glaze)
set(dep_flatbuf     ${CMAKE_SOURCE_DIR}/dependencies/flatbuf)
set(dep_mio         ${CMAKE_SOURCE_DIR}/dependencies/mio)
set(SHARED_LIB_GODOT "gdgame")
if(UNIX)
    set(CMAKE_C_COMPILER "gcc")
    set(CMAKE_CXX_COMPILER "g++")
endif(UNIX)

if(WIN32)
    #add_compile_options(-fsanitize=address)
endif(WIN32)

project(${SHARED_LIB_GODOT})

file(GLOB_RECURSE gdext_sources CONFIGURE_DEPENDS 
    "${CMAKE_SOURCE_DIR}/src/*.h"
    "${CMAKE_SOURCE_DIR}/src/*.hpp"
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    )

# dynamic library for game to use
add_library(${PROJECT_NAME} SHARED ${gdext_sources})

# Run flatc before building
add_subdirectory(${CMAKE_SOURCE_DIR}/src/language)
add_dependencies(${PROJECT_NAME} language_fbs)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$(Configuration)")

# properties
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        # VS_DPI_AWARE "PerMonitor"                                           # Change DPI awareness in Windows
        # VS_DEBUGGER_WORKING_DIRECTORY "$(ProjectDir)/$(Configuration)"      # Set dir for Visual Studio
        CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$(Configuration)"  # Allow dynamic lib to link with static dependencies
    )
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$(Configuration)")
elseif(UNIX)
    find_package(X11)
    string(APPEND LINK_PATHS " -Wl,-rpath,$ORIGIN/lib")
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS ${LINK_PATHS} # executable look for shared libraries in custom directory
    )
endif()
set_target_properties(${PROJECT_NAME}
  PROPERTIES
    # This option tells CMake to generate position-independent code (PIC). 
    # PIC code can be loaded and executed at any address in memory. 
    # This is necessary when building shared/dynamic libraries.
    POSITION_INDEPENDENT_CODE ON
    # This option tells CMake to export the compile commands for the target. 
    # This can be useful for debugging and profiling purposes.	
    CMAKE_EXPORT_COMPILE_COMMANDS ON
    # This option tells CMake to enable interprocedural optimization for the target. 
    # This can improve the performance of the target by optimizing code across multiple functions.
    CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON
    # This option tells CMake to place the static library archive for the target in the specified directory.
    ARCHIVE_OUTPUT_DIRECTORY "${GDEXTENSION_LIB_PATH}"
    # This option tells CMake to place the shared library for the target in the specified directory.
    LIBRARY_OUTPUT_DIRECTORY "${GDEXTENSION_LIB_PATH}"
    # This option tells CMake to place the runtime library for the target in the specified directory.
    RUNTIME_OUTPUT_DIRECTORY "${GDEXTENSION_LIB_PATH}"
    # This option tells CMake to place the program database (PDB) file for the target in the specified directory. 
    # The PDB file contains debugging information for the target.
    CMAKE_PDB_OUTPUT_DIRECTORY "${GDEXTENSION_LIB_PATH}"
    # This option tells CMake to place the compile-time PDB file for the target in the specified directory.
    # The compile-time PDB file contains debugging information that can be used to debug the target while it is being built.
    CMAKE_COMPILE_PDB_OUTPUT_DIRECTORY "${GDEXTENSION_LIB_PATH}"
    # This option tells CMake to set the output name for the target to the specified value.
    OUTPUT_NAME "${gde_lib_name}"
)

# include
target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/utils

    ${dep_godot_cpp}/gdextension
    ${dep_godot_cpp}/include
    ${dep_godot_cpp}/gen/include
    ${dep_glaze}/include
    ${dep_flatbuf}/include
    ${dep_mio}/include
)

# link dynamic libs
target_link_directories(${PROJECT_NAME} PRIVATE 
    ${dep_godot_cpp}/bin
)

# link libs
target_link_libraries(${PROJECT_NAME} 
$<$<PLATFORM_ID:Windows>:
    $<$<CONFIG:Debug>:
        libgodot-cpp.windows.template_debug.x86_64
    >

    $<$<CONFIG:Release>:
        libgodot-cpp.windows.template_release.x86_64
    >
>

$<$<PLATFORM_ID:Linux>:
   $<$<CONFIG:Debug>:
        godot-cpp.linux.template_debug.x86_64
    >

    $<$<CONFIG:Release>:
        godot-cpp.linux.template_release.x86_64
    >
>
)
