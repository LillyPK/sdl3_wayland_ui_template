# SDL3 Wayland UI Template

A small C++20 starting point for SDL3 desktop apps using CMake and Conan 2.

SDL3 is configured as **Wayland-only**:

```text
sdl/*:wayland=True
sdl/*:x11=False
```

The options live in [`conanfile.py`](conanfile.py). Conan downloads and builds
SDL3 from source with those options; this project never builds SDL3 manually.
The recipe also disables X11 in SDL's Wayland dependency stack (xkbcommon,
Cairo, Pango, and PulseAudio), so no X11 development headers are needed.

## Requirements

- CMake 3.24+
- Conan 2
- A C++20 compiler
- Wayland/OpenGL development headers and libraries for your distro
- Ninja is optional; Conan's generated preset selects the default CMake generator

## Build

```bash
# One-time profile setup, if you do not have a Conan profile yet
conan profile detect

# Configure dependencies. This also builds SDL3 with Wayland enabled and X11 disabled.
conan install . --build=missing

# Configure and build the app through the Conan-generated preset
cmake --preset conan-release
cmake --build --preset conan-release

./build/Release/sdl3_wayland_ui_template
```

For a debug build:

```bash
conan install . -s build_type=Debug --build=missing
cmake --preset conan-debug
cmake --build --preset conan-debug

./build/Debug/sdl3_wayland_ui_template
```

Conan writes `CMakeUserPresets.json` and `build/<BuildType>/generators/` during
`conan install`. Both are generated files and are ignored by Git.

## Project layout

```text
.
├── CMakeLists.txt      # app target, links SDL3::SDL3
├── conanfile.py        # dependencies and SDL3 Wayland-only options
├── src/main.cpp        # SDL3 window, renderer, and event loop
└── README.md
```

## Using this as a base

1. Rename the project in `CMakeLists.txt` and `conanfile.py`.
2. Update the window title and app metadata in `src/main.cpp`.
3. Add sources to the `add_executable()` call in `CMakeLists.txt`.
4. Add more Conan requirements to `conanfile.py` as needed.

Press `Esc` to quit, or `F11` to toggle fullscreen. The app logs the active SDL
video driver on startup; with this configuration it should report `wayland`.
