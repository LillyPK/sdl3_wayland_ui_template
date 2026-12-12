from conan import ConanFile
from conan.tools.cmake import CMakeDeps, CMakeToolchain, cmake_layout


class Sdl3WaylandUiTemplate(ConanFile):
    name = "sdl3_wayland_ui_template"
    version = "0.1.0"
    package_type = "application"

    settings = "os", "arch", "compiler", "build_type"

    requires = "sdl/3.4.16"

    default_options = {
        # Wayland-only SDL3. Conan builds SDL3 from source with these options;
        # the project never builds SDL3 itself.
        "sdl/*:wayland": True,
        "sdl/*:x11": False,
        # Keep the Wayland dependency stack free of X11 as well. libdecor
        # (SDL's client-side decorations) pulls in xkbcommon, Cairo, and Pango,
        # all of which enable X11 support by default.
        "xkbcommon/*:with_x11": False,
        "cairo/*:with_xlib": False,
        "cairo/*:with_xlib_xrender": False,
        "cairo/*:with_xcb": False,
        "pango/*:with_xft": False,
        "pulseaudio/*:with_x11": False,
    }

    def layout(self):
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()

        toolchain = CMakeToolchain(self)
        toolchain.generate()
