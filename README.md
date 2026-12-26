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
The opening cutscene plays automatically in full. Controls become active on arrival in the square.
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

## Boss and abilities

The dog gets **+14** on each of its first three tricks worth at least four
card points. The bones track those tricks. Gold means scored, crossed means
cancelled. Bonuses are included in the dog's score. Highest total after 20
tricks wins. The player cannot learn this power.

Elia saves Cambio seme for a trick worth at least four points while the deck
has cards to draw. Once the deck is empty he takes any opportunity. Press Z
to compare the original card with the new trump and return to the trick.
Each first win over Elia or his father reveals a clue and teaches a power
before the rematch menu. Z advances these pages. The first time a power is
available, its button flashes until you use it or play normally. Autosave
keeps tutorial progress, including the current page, across sessions.

Beating Elia and his father unlocks two buttons below the screen. Each lights up only
when usable. Grey buttons are disabled. A red slash marks a power already
used in this match. Click, tap or press the corresponding key once per match.

- **C · Cambio seme** plays the selected losing reply as trump if the lead
  is off-trump, even on a zero-point trick. The original suit
  remains in card memory.
- **N · Non vale!** stops a trump played against your off-trump lead,
  including Elia’s Cambio seme. You take the trick. Alternatively, cancel
  a pending bite bonus and let the dog keep the cards. Press N before
  collecting. When both options apply, use the arrows and Z to choose
  or X to cancel. Stopping a trump leaves that bite available to the dog.

The father uses Non vale! on the first trump that cuts his off-trump lead
even when the trick is worth zero points.

With both unlocked, using Cambio seme also cancels one dog bonus, past or
future. It leaves the manual Non vale! available. Rematches refresh both.
Matches already in progress in PLAY1–PLAY3 saves finish under classic rules.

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

## Install and play offline

Open the game once online using the same address you use for your save.
In a browser that supports installation, choose the install option in the
address bar or browser menu. On iPhone and iPad, use Safari's Share menu
and choose **Add to Home Screen**. Launch the installed game once online
before disconnecting. Browser profiles, devices and standalone apps can
have separate storage. Saves are local and do not sync.

Serve the entire web output over HTTPS or use localhost for testing.
Relative paths support GitHub Pages project subdirectories. The service
worker caches the complete game. The web title shows the release number
and Git commit. The app checks for updates on launch, on returning to
the foreground and when connectivity returns. Once a new build is cached,
choose **Aggiorna** to save and reload, or **Più tardi** to keep playing.
A failed save blocks the restart. Other open tabs can reload separately.
Older installations without the prompt need one extra step after opening
online. Close all game tabs and app windows, then reopen. Clearing site
data also deletes the local save.

## Getting started

- `make run` builds and launches the desktop version.
- `make test-briscola` checks the two-player Briscola rules and compares the three opponents with a C99 compiler only. Each pair plays the same 1,000 deals twice, swapping seats. Results are reported from the first opponent’s perspective.
- `make test-boss` compares four unlock combinations over 160,000 games against the dog using the father’s strategy.
- `make test-story` runs the full adventure, map, dialogue, replay and save tests without raylib.
- `make test` also checks movement, jumping, stretching, screen boundaries, and control layout without opening a window.
- `make test-pwa` checks the manifest, icons, cache contents and version changes using Python 3.
- `node tests/pwa-update.cjs` runs an optional browser test after `make web`. It requires Playwright with Chromium or `PLAY_CHANNEL=chrome` for installed Chrome.
- `make web` packages the installable offline game in `build/6.2/web/`. It requires Python 3 and Emscripten with `emcc` on your `PATH`.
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
