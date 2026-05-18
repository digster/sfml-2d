// =============================================================================
//  main.cpp  --  Program entry point.
//
//  Deliberately tiny: all behavior lives in the Game class. Edit Game.cpp's
//  update()/render() to start building your own experiments, or use the
//  Draw:: helpers from anywhere.
//
//  macOS note: the window and its event loop MUST live on the main thread.
//  Keeping everything in main() (no worker threads touching the window)
//  satisfies that requirement.
// =============================================================================

#include "Game.hpp"
#include "Log.hpp"

int main() {
    // Flip this to Log::Level::Debug to also see resize messages, etc.
    Log::setLevel(Log::Level::Info);

    Game game(960, 540, "SFML 2D Template");
    game.run();

    return 0;
}
