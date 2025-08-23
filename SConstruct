#!/usr/bin/env python
import fnmatch
import os
import sys

env = SConscript("dependencies/godot-cpp/SConstruct")

# For reference:
# - CCFLAGS are compilation flags shared between C and C++
# - CFLAGS are for C-specific compilation flags
# - CXXFLAGS are for C++-specific compilation flags
# - CPPFLAGS are for pre-processor flags
# - CPPDEFINES are for pre-processor defines
# - LINKFLAGS are for linking flags

# Glob cpp files recursively
sources = []
for root, dirnames, filenames in os.walk('src/'):
  for filename in fnmatch.filter(filenames, '*.cpp'):
    path = os.path.join(root, filename)
    print(path)
    sources.append(Glob(path))
# sources = Glob("src/*.cpp") + Glob("src/**/*.cpp") + Glob("src/**/**/*.cpp")
print("sources: ", sources)

# Include paths
INCLUDE = [
    "src/",
    "dependencies/sdl3/include/"]
LIBS=[
    "SDL3"]
LIBPATH=[
    "dependencies/sdl3/build/Debug/"]

env.Append(
    CPPPATH=INCLUDE,
    LIBS=LIBS,
    LIBPATH=LIBPATH)

if env["platform"] == "macos":
    library = env.SharedLibrary(
        "bin/libgdexample.{}.{}.framework/libgdexample.{}.{}".format(
            env["platform"], env["target"], env["platform"], env["target"]
        ),
        source=sources,
    )
elif env["platform"] == "ios":
    if env["ios_simulator"]:
        library = env.StaticLibrary(
            "bin/libgdexample.{}.{}.simulator.a".format(env["platform"], env["target"]),
            source=sources,
        )
    else:
        library = env.StaticLibrary(
            "bin/libgdexample.{}.{}.a".format(env["platform"], env["target"]),
            source=sources,
        )
else:
    library = env.SharedLibrary(
        "bin/libgdexample{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
        source=sources,
    )

Default(library)
