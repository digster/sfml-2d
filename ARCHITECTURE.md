# Architecture

## Big picture

A single-binary SFML 3 application. Everything runs on the **main thread**
(required on macOS — see below). Control flows in one direction:

```
main.cpp
  └─ constructs Game(width, height, title)
       └─ Game::run()                 ← the loop, blocks until window closes
            ├─ processInput()         ← discrete OS events  (close/Esc/resize)
            ├─ update(dt)             ← continuous state     (real-time keys)
            └─ render()               ← clear → Draw:: helpers → display
```

Two leaf modules have **no dependency on the window** and are reused freely:

- `Draw`  — shape factories, draw wrappers, color & math helpers.
- `Log`   — header-only leveled logger.

## Components

| File         | Responsibility                                                       |
| ------------ | -------------------------------------------------------------------- |
| `main.cpp`   | Entry point. Sets the log level, constructs and runs `Game`.         |
| `Game.*`     | Owns `sf::RenderWindow` + `sf::Clock`; the 3-phase loop; resize/view. |
| `Draw.*`     | `makeX()` factories (return configured shapes) + `drawX()` wrappers + `rgb/rgba`, `distance/lerp/clamp`. |
| `Log.hpp`    | `Log::debug/info/warn/error`, gated by a settable minimum level.      |
| `tests/`     | Assert-based unit tests for the pure `Draw` helpers (no window).      |

### Why the factory / wrapper split in `Draw`

`makeCircle/makeRectangle/makeTriangle/makeLine` return a fully-configured
SFML shape **by value** and never touch a render target. The thin
`drawCircle/...` wrappers just `target.draw(makeX(...))`. This split is what
lets `tests/test_draw.cpp` verify geometry/color by asserting on shape
**getters** without ever opening a window — so tests run headless / in CI.

**Anchoring convention:** circles & rectangles are *center-anchored* (origin
moved to the middle, so `position` = visual center). Triangles and lines are
defined by their explicit world-space points. Documented in `Draw.hpp`.

## Data flow per frame

1. `processInput()` drains `pollEvent()` — sets window-closed flag, handles
   `Resized` by remapping the `sf::View` to the new pixel rectangle.
2. `dt = clock.restart().asSeconds()` — seconds since the previous frame.
3. `update(dt)` reads real-time keyboard state, integrates position
   (`pos += velocity * speed * dt`), clamps to window bounds.
4. `render()` clears the back buffer, issues `Draw::` calls, then
   `display()` swaps buffers (everything appears at once — no tearing).

Frame rate is capped via `setFramerateLimit(60)` so the loop doesn't spin a
core at thousands of fps.

## macOS-specific notes

- **Main-thread rule:** on macOS the window and its event loop must live on
  the main thread (Cocoa requirement). The design keeps *all* window/event
  code in `main` → `Game` on the main thread; do not poll events or create
  the window from a worker thread.
- **No `.app` bundle needed:** SFML 3 creates a window fine for a plain
  command-line binary run from the terminal.
- **Homebrew prefix differs by arch:** Apple Silicon `/opt/homebrew`, Intel
  `/usr/local`. The Makefile resolves it with `brew --prefix`.
- **Runtime dylib lookup:** the binary is linked with
  `-Wl,-rpath,$(BREW)/lib`. Without that rpath it compiles but fails to
  launch ("image not found") because macOS doesn't search Homebrew's lib dir.

## Build workflow

`make` → per-file `src/%.cpp` → `build/%.o` → linked to `bin/sfml-2d`.
Object files recompile when any `src/*.hpp` changes (header dependency in the
pattern rule). `make test` compiles only `Draw.cpp` + the test file.
`debug`/`release` override the optimization flags and force a clean rebuild.
A `check-sfml` prerequisite fails fast with an install hint if the SFML
headers are missing.

## SFML 3 vs 2.x cheat sheet

Most tutorials online are 2.x and **will not compile** here. Key differences
used in this codebase:

| Concern        | SFML 2.x (old)                          | SFML 3 (used here)                              |
| -------------- | --------------------------------------- | ----------------------------------------------- |
| Video mode     | `sf::VideoMode(w, h)`                    | `sf::VideoMode({w, h})` (Vector2u)              |
| Event poll     | `sf::Event e; while(win.pollEvent(e))`  | `while (const std::optional e = win.pollEvent())` |
| Event test     | `e.type == sf::Event::Closed`           | `e->is<sf::Event::Closed>()`                    |
| Event data     | `e.key.code`                            | `e->getIf<sf::Event::KeyPressed>()->code`       |
| Key enum       | `sf::Keyboard::Escape`                  | `sf::Keyboard::Key::Escape` (scoped)            |
| Resize size    | `e.size.width / e.size.height`          | `resized->size` (`sf::Vector2u`)                |
| Rotation       | `shape.setRotation(90.f)` (degrees)     | `shape.setRotation(sf::degrees(90.f))`          |
| Language std   | C++03+                                  | **C++17 required**                              |
