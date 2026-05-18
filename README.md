# SFML 2D Template (macOS)

A small, heavily-commented starting point for 2D experiments with
**SFML 3** on macOS. It gives you a clean game loop, a working
display + input pipeline, and a reusable set of shape-drawing helpers — all
driven by a `Makefile`.

> The code targets the **SFML 3 API**, which differs significantly from the
> SFML 2.x examples found in most online tutorials. See
> [`ARCHITECTURE.md`](ARCHITECTURE.md) for a 3-vs-2 cheat sheet.

## Prerequisite

SFML is **not** bundled — install it once via Homebrew:

```sh
brew install sfml          # SFML 3.x + flac, freetype, libogg, libvorbis
```

The Makefile auto-detects the Homebrew prefix, so this works on both
Apple Silicon (`/opt/homebrew`) and Intel (`/usr/local`) Macs.

## Usage

| Command        | What it does                                              |
| -------------- | --------------------------------------------------------- |
| `make`         | Build the app (default target → `bin/sfml-2d`)            |
| `make run`     | Build, then launch the window                             |
| `make test`    | Build & run the dependency-free unit tests                |
| `make debug`   | Debug build (`-O0 -g`), launch under `lldb`               |
| `make release` | Optimized build (`-O2 -DNDEBUG`)                          |
| `make clean`   | Remove `build/` and `bin/`                                |
| `make help`    | List all targets                                          |

## Controls

| Input                       | Action                          |
| --------------------------- | ------------------------------- |
| `W` `A` `S` `D` / arrow keys| Move the cyan circle            |
| `Esc` or window close box   | Quit                            |

The window is resizable; geometry stays correct (no stretching).

## Project layout

```
src/
  main.cpp     entry point (sets log level, runs Game)
  Game.*       window + the processInput/update/render loop
  Draw.*       reusable shape factories + draw wrappers + color/math helpers
  Log.hpp      header-only leveled logger (Debug/Info/Warn/Error)
tests/
  test_draw.cpp   no-framework assert tests for the pure Draw helpers
```

## Writing your own experiment

Most edits happen in [`src/Game.cpp`](src/Game.cpp):

- **Game state** → add fields to `Game` in `src/Game.hpp`.
- **Logic** → edit `Game::update(float dt)` (`dt` is seconds since last frame).
- **Visuals** → edit `Game::render()` using the `Draw::` helpers, e.g.:

```cpp
Draw::drawCircle(m_window, {x, y}, radius, Draw::rgb(90, 220, 220));
Draw::drawRectangle(m_window, center, {w, h}, fill, outline, 2.f);
Draw::drawLine(m_window, a, b, Draw::rgb(255, 210, 90), 4.f);
```

`Draw` circles and rectangles are **center-anchored** (the position you pass is
the visual center). See [`src/Draw.hpp`](src/Draw.hpp) for the full API.

## License

MIT — see [`LICENSE`](LICENSE).
