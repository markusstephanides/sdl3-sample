# sdl3-sample

Minimal starting point for SDL3 + SDL3_image using CMake and CPM. Builds for desktop (Windows/Linux/macOS) and web (Emscripten).

## Dependencies

Dependencies are pulled automatically via [CPM](https://github.com/cpm-cmake/CPM.cmake):

- SDL3 (shared on desktop, static on web)
- SDL3_image with vendored PNG/JPG support

A shared CPM source cache (`.cpm-cache/`) is used across all presets so dependencies are only downloaded once.

## Building for desktop

```sh
cmake --preset desktop
cmake --build --preset desktop
```

There's also a `desktop-release` preset for optimized builds.

## Building for web

Requires [Emscripten](https://emscripten.org/docs/getting_started/downloads.html). The emsdk path is set in `CMakePresets.json` under the `web` preset — update the `CMAKE_TOOLCHAIN_FILE` path if your emsdk is installed somewhere else.

```sh
cmake --preset web
cmake --build --preset web
```

Output goes to `build/web/` as `index.html` + `.js`/`.wasm`/`.data`. Serve it with any HTTP server:

```sh
cd build/web && python -m http.server 8080
```

## Compile commands

`CMAKE_EXPORT_COMPILE_COMMANDS` is enabled. The `.clangd` file in the project root points to `build/desktop/compile_commands.json` so clangd picks it up automatically.

## Assets

Drop files into `assets/` and they'll be available at runtime. On web, they get preloaded into the virtual filesystem automatically.
