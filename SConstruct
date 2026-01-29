#!/usr/bin/env python
import fnmatch
import os

env = SConscript("dependencies/godot-cpp/SConstruct")

# For reference:
# - CCFLAGS are compilation flags shared between C and C++
# - CFLAGS are for C-specific compilation flags
# - CXXFLAGS are for C++-specific compilation flags
# - CPPFLAGS are for pre-processor flags
# - CPPDEFINES are for pre-processor defines
# - LINKFLAGS are for linking flags

# Include paths
INCLUDE = [
    "src/", "src/utils/",
    "dependencies/json/include/",
    "dependencies/glaze/include/",
    "dependencies/flatbuf/include/",
    "dependencies/mio/include/",
]

env.Append(CPPPATH=INCLUDE)

# Glob cpp files recursively
sources = []
for root, dirnames, filenames in os.walk('src/'):
  for filename in fnmatch.filter(filenames, '*.cpp'):
    path = os.path.join(root, filename)
    print(path)
    sources.append(Glob(path))

if env["platform"] == "macos":
    env.Append(CXXFLAGS=["-std=c++23"])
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
elif env["platform"] == "windows":
    env.Append(CXXFLAGS=["/std:c++latest"])
    library = env.SharedLibrary(
        "bin/libgdexample{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
        source=sources,
    )
else:
    env.Append(CXXFLAGS=["-std=c++23"])
    library = env.SharedLibrary(
        "bin/libgdexample{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
        source=sources,
    )

# Add cache based on build target
print("Building for target: ", env["target"])
cache_path = os.path.join("cache", env["target"])
CacheDir(cache_path)
Decider("MD5")

# env.NoCache(library)
Default(library)
# """