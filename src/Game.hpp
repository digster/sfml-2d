// =============================================================================
//  Game.hpp  --  Owns the window and runs the classic game loop.
// =============================================================================
//
//  Lifecycle:
//      Game game(960, 540, "title");
//      game.run();                      // blocks until the window closes
//
//  The loop is a textbook three-phase cycle:
//      processInput()  -> drain the OS event queue
//      update(dt)      -> advance simulation by the elapsed time
//      render()        -> clear, draw, display
// =============================================================================

#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>

#include <string>

class Game {
public:
    // Creates the window at the given size. `title` shows in the title bar.
    Game(unsigned width, unsigned height, const std::string& title);

    // Runs the game loop. Returns when the window is closed.
    void run();

private:
    void processInput();          // discrete events: close / Esc / resize
    void update(float dt);        // continuous state advance (dt in seconds)
    void render();                // clear -> draw scene -> display
    void onResize(sf::Vector2u newSize);  // keep the view 1:1 with pixels

    sf::RenderWindow m_window;
    sf::Clock        m_clock;     // measures per-frame delta time

    // --- Demo state: a single keyboard-movable shape ------------------------
    sf::Vector2f m_playerPos;     // center of the movable circle (pixels)
    float        m_playerRadius = 24.f;
    float        m_playerSpeed  = 280.f;  // pixels per second
};
