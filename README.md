# Windowed F11 (Geode mod)

A Windows-only Geode mod for Geometry Dash.

## What it does
- F11 switches fullscreen to a normal, decorated window.
- The window is centered and defaults to 90% of the monitor size.
- Press F11 again to return to fullscreen.
- The keybind and window scale are configurable in Geode mod settings.

## Important compatibility note
This project targets Geometry Dash **2.2091 on Windows** and Geode SDK **v6.1.0** as its initial build target. Geode/Geometry Dash versions can change their internal window implementation. The code uses `CCEGLView::m_pMainWindow` as the game's GLFW window; if your installed SDK exposes that member differently, the compiler will identify the required adjustment.

This is a source project, not a prebuilt `.geode` binary. It has not been compiled or runtime-tested in this environment.

## Build
1. Install the Geode SDK and its required CMake toolchain using the official guide: https://docs.geode-sdk.org/
2. Set the `GEODE_SDK` environment variable to the SDK directory.
3. Open this folder in the Geode-supported CMake workflow (or run CMake from a developer terminal).
4. Build the `WindowedF11` target.
5. The build should produce a `.geode` package. Install it through Geode's **Install from file** option.

## If it does not compile
Send the complete compiler error and your Geometry Dash + Geode versions. Do not install a binary from an untrusted source.
