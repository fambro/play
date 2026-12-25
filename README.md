# PLAY

A game prototype built for fun in C99 with raylib.

## La Partita: 2026

Use up/down and Z to choose **Nuova Partita** (new game) or **Continua**
(resume). Starting over requires confirmation if a save exists. Press Z
to replace it or X to cancel. Press P or tap the power button above the screen
to save and turn off the console. Powering it back on opens the title menu.

Your dog has taken the board game. Five friends are waiting at Bar Gigi.
Use Z to interact with the bicycle, pick up the bag and enter the bar.
Look at the prompt next to each character to see when a challenge is
available. Elia and his father offer optional matches and clues.
The opening cutscene plays automatically. Z advances one scene and X skips to the square.
At the end, Z replays the final conversation.

## Briscola

Explore the park with the arrows. Elia and the dog are near the monument.
Follow the BAR sign east across the road to find the father at Bar Gigi.
Press Z to talk or X to start an available challenge. Use left/right to
choose a card, Z to play it, then Z again to collect the trick. The exposed
trump is on the left of the table beside the deck. The opponent plays in
the middle-left slot and you play in the middle-right slot. X opens the exit
prompt. After 20 tricks press Z for a rematch or X to return to the map.
The on-screen controls also accept clicks and taps.

## Dialogue and autosave

Press Z to advance a conversation or X to leave it. Speak to an opponent
again after beating them to hear their new lines. To start over, turn the console off and back on,
then choose **Nuova Partita** and confirm with Z.

Continua resumes from one autosave slot, including puzzle progress
and the ending. Older PLAY1 and PLAY2 saves are upgraded when loaded. Desktop builds write
`gblike.save` in the working directory via a temporary file and rename.
Walking is saved every half second, on stopping and on normal exit.
The web build uses the same key in localStorage, scoped to the current
browser and origin (including the port). Changes to dialogue, victories
and card play are saved immediately. Exit prompts are temporary.
An unreadable save is preserved until you explicitly restart.

## Getting started

- `make run` builds and launches the desktop version.
- `make test-briscola` checks the two-player Briscola rules and compares the three opponents with a C99 compiler only. Each pair plays the same 1,000 deals twice, swapping seats. Results are reported from the first opponent’s perspective.
- `make test-story` runs the full adventure, map, dialogue, replay and save tests without raylib.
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
