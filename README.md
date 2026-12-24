# PLAY

A game prototype built for fun in C99 with raylib.

## Briscola

Pick an opponent with the arrows and press Z to start. Use left/right to
choose a card, Z to play it, then Z again to collect the trick. The exposed
trump is on the left of the table beside the deck. The opponent plays in
the middle-left slot and you play in the middle-right slot. X opens the exit
prompt. After 20 tricks press Z for a rematch or X to change opponents.
The on-screen controls also accept clicks and taps.

## Getting started

- `make run` builds and launches the desktop version.
- `make test-briscola` checks the two-player Briscola rules and compares the three opponents with a C99 compiler only. Each pair plays the same 1,000 deals twice, swapping seats. Results are reported from the first opponent’s perspective.
- `make test` also checks movement, jumping, stretching, screen boundaries, and control layout without opening a window.
- `make web` generates HTML, JavaScript, and WebAssembly files in `build/6.2/web/`. It requires Emscripten with `emcc` on your `PATH`.
- `make serve` builds the web version and uses Python 3 to serve the game at [localhost](http://localhost:8000).

If the local copy of raylib is missing, Make downloads it from GitHub.

## Development monitoring

Run `make dev` for terminal output or `make serve-dev` for the browser console.
Both report average FPS and milliseconds per frame once a second. Frame times
include waiting for the frame cap or display refresh.

- On macOS, `PLAY RSS` is the process's resident memory. GPU utilization and
  shared memory are device-wide driver readings, including other apps.
  Unavailable counters show `n/a`. On Apple Silicon, CPU and GPU share memory,
  so adding these figures can double-count allocations.
- In the browser, `Wasm capacity` is the current size of WebAssembly linear
  memory, including unused space. It excludes browser and GPU allocations.
- Other desktop platforms report frame timing only.

The regular builds and GitHub Pages deployment exclude the monitor.

## Third-party libraries

PLAY includes the source code for [raylib 6.2](https://github.com/raysan5/raylib/releases/tag/6.2), developed by Ramon Santamaria and the raylib community and distributed under the [zlib/libpng license](vendor/raylib-6.2/LICENSE).
