<div align="center">

# wwin

**A C++20 glfw wrapper for modern projects.**

<br>

<a href="https://isocpp.org/"><img src="https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white" alt="C++20"></a>
<a href="https://cmake.org/"><img src="https://img.shields.io/badge/CMake-3.25%2B-064F8C?logo=cmake&logoColor=white" alt="CMake 3.25+"></a>

[Requirements](#requirements) · [Build](#build) · [Tests](#run-the-tests) · [Example](#run-the-example) · [Usage](#use-it-in-your-project)

</div>

---

`wwin` builds on `wcore` and wraps glfw behind a clean C++20 API.

## Requirements

| Requirement | Details |
| --- | --- |
| **CMake** | 3.25 or newer |
| **Compiler** | A compiler with C++20 support |
| **Network access** | Needed on the first configure: Catch2, `wcore` and `glfw` are fetched by CMake |

> [!NOTE]
> **macOS:** install the Xcode Command Line Tools (for the Cocoa and QuartzCore frameworks).
>
> **Linux:** install the X11 development packages GLFW needs. On Ubuntu/Debian:
>
> ```sh
> sudo apt install build-essential cmake ninja-build pkg-config \
>   libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxext-dev
> ```
>
> Wayland support is opt-in (see `WWIN_BUILD_WAYLAND` below). To enable it,
> install `libwayland-dev` and `libxkbcommon-dev` and configure with
> `-DWWIN_BUILD_WAYLAND=ON`.

## Get the source

```sh
git clone https://github.com/descreetStudios/wwin.git
cd wwin
```

## Build

The project ships with CMake presets for Windows, Linux, and macOS, covering
the common compilers and the `Debug`, `Release`, and `RelWithDebInfo` (`reldeb`)
configurations. Each preset configures into its own directory,
`build/<preset-name>`.

List the presets available on your platform:

```sh
cmake --list-presets
```

Then configure and build:

```sh
# Windows / MSVC
cmake --preset windows-msvc-debug
cmake --build --preset windows-msvc-debug

# Linux / GCC
cmake --preset linux-gcc-debug
cmake --build --preset linux-gcc-debug

# macOS / Clang
cmake --preset macos-clang-debug
cmake --build --preset macos-clang-debug
```

Replace `debug` with `release` or `reldeb`, and the compiler prefix with one
of the supported toolchains:

| Platform | Presets |
| --- | --- |
| **Windows** | `windows-msvc-*`, `windows-clang-*`, `windows-mingw-*` |
| **Linux** | `linux-gcc-*`, `linux-clang-*` |
| **macOS** | `macos-clang-*` |

> [!IMPORTANT]
> The presets use the **Ninja** generator,
> so `ninja` and the selected compiler must be on your `PATH`.

Platform notes:

- **Windows:** run from a **Developer PowerShell** or **x64 Native Tools Command
  Prompt for Visual Studio** so that `cl` and the bundled `ninja.exe` are
  available. The Clang and MinGW presets require those toolchains to be installed.
- **macOS:** the Xcode Command Line Tools provide `clang++`, Ninja, and the
  Cocoa/QuartzCore frameworks.

### Manual configuration

Prefer not to use presets? Configure manually:

```sh
cmake -S . -B build
cmake --build build
```

> [!TIP]
> Use `-DCMAKE_BUILD_TYPE=Release` with single-config generators (Ninja,
> Makefiles) and `--config Release` with multi-config generators (Visual Studio).

### Build options

| Option | Default | Description |
| --- | --- | --- |
| `WWIN_BUILD_TESTS` | `ON` when top-level | Build the test suite |
| `WWIN_BUILD_EXAMPLE` | `ON` when top-level | Build the example |
| `WWIN_BUILD_WAYLAND` | `OFF` | Enable GLFW's Wayland backend on Linux (`OFF` uses X11 only) |

> [!NOTE]
> When `wwin` is added as a subdirectory of another project, tests and the
> example default to `OFF`, so the parent build is not affected. If a sibling
> `wcore` checkout is not present, it is fetched from GitHub.

## Run the tests

```sh
ctest --test-dir build/windows-msvc-debug --output-on-failure
```

Use the directory of the preset you built. With a multi-config generator, add
`-C <Config>`.

The tests use [Catch2](https://github.com/catchorg/Catch2) v3, fetched
automatically at configure time. Test discovery is registered with CTest, so
each `TEST_CASE` runs as an individual test.

## Run the example

```sh
cmake --build --preset windows-msvc-debug --target wwin_example
./build/windows-msvc-debug/example/wwin_example.exe
```

## Use it in your project

### As a subdirectory

```cmake
add_subdirectory(third_party/wwin)

target_link_libraries(my_app PRIVATE wwin::wwin)
```

### With FetchContent

```cmake
include(FetchContent)

FetchContent_Declare(wwin
	GIT_REPOSITORY https://github.com/descreetStudios/wwin.git
	GIT_TAG v1.0.3
)
FetchContent_MakeAvailable(wwin)

target_link_libraries(my_app PRIVATE wwin::wwin)
```

In both cases the include directories and the glfw dependency come from the
target. Include public headers by their path under `<wwin/...>`.

Public headers are opt-in: include only the modules you use.

> [!NOTE]
> The roadmap is expected to grow, but the package name, target name, and header layout are intended to remain stable.
