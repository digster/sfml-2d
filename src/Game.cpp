// =============================================================================
//  Game.cpp  --  Game loop implementation. Targets the SFML 3 API.
// =============================================================================
//
//  SFML 3 vs 2.x reminders (most online examples are 2.x and will NOT compile):
//    - sf::VideoMode takes a Vector2u:  sf::VideoMode({w, h})
//    - pollEvent() returns std::optional<sf::Event>
//    - test type with  event->is<sf::Event::Closed>()
//    - get data with    event->getIf<sf::Event::KeyPressed>()
//    - scoped enums:     sf::Keyboard::Key::Escape
//    - rotation/angles:  sf::Angle  (see Draw.cpp)
// =============================================================================

#include "Game.hpp"

#include "Draw.hpp"
#include "Log.hpp"

#include <SFML/Graphics/View.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>

#include <optional>
#include <string>

// ---------------------------------------------------------------------------
//  Construction
// ---------------------------------------------------------------------------

Game::Game(unsigned width, unsigned height, const std::string& title)
    : m_window(sf::VideoMode({width, height}), title) {
    // Cap the frame rate so the loop doesn't spin at thousands of fps and peg
    // a CPU core. setVerticalSyncEnabled(true) is an alternative (ties to the
    // monitor refresh) but can't be combined with setFramerateLimit.
    m_window.setFramerateLimit(60);

    // Start the movable shape in the center of the window.
    m_playerPos = {width / 2.f, height / 2.f};

    Log::info("window created (" + std::to_string(width) + "x" +
              std::to_string(height) + ")");
}

// ---------------------------------------------------------------------------
//  Main loop
// ---------------------------------------------------------------------------

void Game::run() {
    while (m_window.isOpen()) {
        processInput();

        // restart() returns the time since the previous call and resets the
        // clock in one atomic step -> this is our per-frame delta time.
        const float dt = m_clock.restart().asSeconds();

        update(dt);
        render();
    }
    Log::info("window closed -- shutting down");
}

// ---------------------------------------------------------------------------
//  1. Input  --  discrete, one-shot events
// ---------------------------------------------------------------------------

void Game::processInput() {
    // SFML 3 event loop: pollEvent() yields std::optional<sf::Event>; the loop
    // ends when the queue is drained (the optional is empty).
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            // Title-bar close button / Cmd+Q.
            m_window.close();
        } else if (const auto* key =
                       event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Escape) {
                m_window.close();
            }
        } else if (const auto* resized =
                       event->getIf<sf::Event::Resized>()) {
            onResize(resized->size);
        }
    }
}

void Game::onResize(sf::Vector2u newSize) {
    // Guard against a zero-dimension window (can happen on some WMs while
    // dragging); a zero-area view would corrupt all subsequent rendering.
    if (newSize.x == 0 || newSize.y == 0) return;

    // Remap the visible area to exactly the new pixel rectangle so one world
    // unit stays one pixel -- circles stay circular instead of stretching.
    const sf::FloatRect area({0.f, 0.f},
                             {static_cast<float>(newSize.x),
                              static_cast<float>(newSize.y)});
    m_window.setView(sf::View(area));

    Log::debug("resized to " + std::to_string(newSize.x) + "x" +
               std::to_string(newSize.y));
}

// ---------------------------------------------------------------------------
//  2. Update  --  continuous, time-based state advance
// ---------------------------------------------------------------------------

void Game::update(float dt) {
    // Real-time keyboard state (independent of OS key-repeat). Pressing two
    // opposing keys nets to zero -> the shape simply stops, no jitter.
    using Key = sf::Keyboard::Key;
    const auto down = [](Key k) { return sf::Keyboard::isKeyPressed(k); };

    sf::Vector2f velocity{0.f, 0.f};
    if (down(Key::A) || down(Key::Left))  velocity.x -= 1.f;
    if (down(Key::D) || down(Key::Right)) velocity.x += 1.f;
    if (down(Key::W) || down(Key::Up))    velocity.y -= 1.f;
    if (down(Key::S) || down(Key::Down))  velocity.y += 1.f;

    // dt makes movement frame-rate independent: same speed at 30 or 144 fps.
    m_playerPos += velocity * m_playerSpeed * dt;

    // Keep the whole circle inside the current window bounds.
    const sf::Vector2u win = m_window.getSize();
    m_playerPos.x = Draw::clamp(m_playerPos.x, m_playerRadius,
                                win.x - m_playerRadius);
    m_playerPos.y = Draw::clamp(m_playerPos.y, m_playerRadius,
                                win.y - m_playerRadius);
}

// ---------------------------------------------------------------------------
//  3. Render  --  clear, draw the demo scene, display
// ---------------------------------------------------------------------------

void Game::render() {
    // 1) Clear the back buffer to a dark slate color.
    m_window.clear(Draw::rgb(24, 26, 32));

    const sf::Vector2u win = m_window.getSize();
    const auto W = static_cast<float>(win.x);
    const auto H = static_cast<float>(win.y);

    // 2) A few static shapes demonstrating each Draw helper.
    Draw::drawRectangle(m_window, {W * 0.25f, H * 0.30f}, {160.f, 100.f},
                        Draw::rgb(70, 130, 220),       // fill
                        Draw::rgb(220, 230, 255), 3.f);  // outline

    Draw::drawCircle(m_window, {W * 0.50f, H * 0.30f}, 55.f,
                     Draw::rgb(230, 120, 90));

    Draw::drawTriangle(m_window, {W * 0.72f, H * 0.20f},
                       {W * 0.66f, H * 0.42f}, {W * 0.80f, H * 0.42f},
                       Draw::rgb(120, 210, 140));

    Draw::drawLine(m_window, {W * 0.15f, H * 0.70f},
                   {W * 0.85f, H * 0.62f}, Draw::rgb(240, 210, 90), 4.f);

    // 3) The keyboard-movable shape, plus a debug dot at its exact center.
    Draw::drawCircle(m_window, m_playerPos, m_playerRadius,
                     Draw::rgb(90, 220, 220),
                     Draw::rgb(240, 255, 255), 2.f);
    Draw::drawPoint(m_window, m_playerPos, Draw::rgb(255, 80, 80), 3.f);

    // 4) Swap buffers -> everything drawn this frame becomes visible at once.
    m_window.display();
}
