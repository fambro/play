# PLAY

A game prototype built for fun in C99 with raylib.

## Getting started

- `make run` builds and launches the desktop version.
- `make test` checks movement, jumping, stretching, screen boundaries, and control layout without opening a window.
- `make web` generates HTML, JavaScript, and WebAssembly files in `build/6.2/web/`. It requires Emscripten with `emcc` on your `PATH`.
- `make serve` builds the web version and uses Python 3 to serve the game at [localhost](http://localhost:8000).

If the local copy of raylib is missing, Make downloads it from GitHub.

## Third-party libraries

PLAY includes the source code for [raylib 6.2](https://github.com/raysan5/raylib/releases/tag/6.2), developed by Ramon Santamaria and the raylib community and distributed under the [zlib/libpng license](vendor/raylib-6.2/LICENSE).
