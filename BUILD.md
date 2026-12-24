# Building Karna

Use CMake 3.25+, Ninja, a C11 compiler and the SDL3 development package
(3.2 or newer). On Windows run from a Visual Studio developer shell.

From the repository root on Linux or Windows, configure, compile and test:

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
./build/debug/hello_world
```

On Windows the executable ends in .exe. On macOS use
`open build/debug/hello_world.app`. Close the window to quit.
CTest checks that the event loop exits on window close and quit without a GPU.

After editing C files, repeat just the build command. Add new source files
to the karna target in CMakeLists.txt. For the static library alone run
`cmake --build --preset debug --target karna`.
Point clangd at build/debug for compile_commands.json.

Replace debug throughout with release for optimization or sanitize for
AddressSanitizer and UndefinedBehaviorSanitizer on supported GCC/Clang hosts.
Use `cmake --fresh --preset debug` to reset cached configuration options.

## SDL selection

Use one of these configure commands in place of the first command above.

```sh
# Fetch release-3.2.10 using Git (requires network and SDL build dependencies)
cmake --preset debug -DKARNA_USE_SYSTEM_SDL=OFF

# Build from an existing SDL source tree
cmake --preset debug -DKARNA_SDL_SOURCE=/absolute/path/to/SDL

# Locate an installed package in a custom prefix
cmake --preset debug -DCMAKE_PREFIX_PATH=/absolute/path/to/prefix
```

A parent project's SDL3::SDL3 target takes precedence, then KARNA_SDL_SOURCE,
then the system/download switch. Options persist per preset until reset.

## Embedding

From a parent CMake project with Karna checked out under external/karna:

```cmake
add_subdirectory(external/karna)
add_executable(game main.c)
target_link_libraries(game PRIVATE karna::karna)
```

Link SDL3::SDL3 directly as well if your entry point uses SDL headers
like examples/main.c. The example and tests default off when embedded.

## Cross-compiling

Use a separate build directory per target and the target's SDL build.
For example, to compile the native Android demo library with an installed NDK:

```sh
cmake -S . -B build/android -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-28 \
  -DKARNA_SDL_SOURCE=/absolute/path/to/SDL
cmake --build build/android --target hello_world
```

This produces libmain.so. Use SDL's Android Gradle project for the activity,
native library packaging and APK. For iOS use the Xcode generator on macOS
with -DCMAKE_SYSTEM_NAME=iOS, a target SDL checkout and your signing settings.
For console SDK projects supply the platform SDL target in a private parent
project and link karna::karna. Platform packaging, signing and console SDK
integration are outside this starter.
