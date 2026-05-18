// =============================================================================
//  Draw.hpp  --  Reusable 2D shape/drawing helpers built on SFML 3.
// =============================================================================
//
//  Two layers of API:
//
//    1. Pure FACTORIES  ( makeCircle / makeRectangle / makeTriangle / makeLine )
//       Return a fully-configured SFML shape *by value*. They never touch a
//       window, so they are trivially unit-testable (see tests/test_draw.cpp):
//       just construct one and assert on its getters.
//
//    2. Convenience WRAPPERS ( drawCircle / drawRectangle / ... )
//       One-liners that build a shape via the factory and immediately draw it
//       onto any sf::RenderTarget (an sf::RenderWindow is a RenderTarget).
//
//  Plus small COLOR and MATH helpers used across the template.
//
//  Anchoring convention:
//    - Circle & Rectangle are CENTER-anchored: the position you pass is the
//      visual center (origin is set accordingly). Best default for games.
//    - Triangle is defined by its three explicit world-space vertices.
//    - Line is defined by its two explicit world-space endpoints.
// =============================================================================

#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstdint>

namespace Draw {

// ---------------------------------------------------------------------------
//  Color helpers
// ---------------------------------------------------------------------------

// Opaque RGB color.  rgb(255, 128, 0) -> orange.
inline sf::Color rgb(std::uint8_t r, std::uint8_t g, std::uint8_t b) {
    return sf::Color(r, g, b);
}

// RGB color with explicit alpha (0 = fully transparent, 255 = opaque).
inline sf::Color rgba(std::uint8_t r, std::uint8_t g, std::uint8_t b,
                       std::uint8_t a) {
    return sf::Color(r, g, b, a);
}

// ---------------------------------------------------------------------------
//  Math helpers (pure, window-free -- safe to unit test)
// ---------------------------------------------------------------------------

// Euclidean distance between two points.
float distance(sf::Vector2f a, sf::Vector2f b);

// Linear interpolation. t is NOT clamped: t<0 / t>1 extrapolate intentionally.
float       lerp(float a, float b, float t);
sf::Vector2f lerp(sf::Vector2f a, sf::Vector2f b, float t);

// Clamp v into [lo, hi]. Unlike std::clamp this is SAFE when lo > hi -- the
// bounds are swapped instead of triggering undefined behavior.
float clamp(float v, float lo, float hi);

// ---------------------------------------------------------------------------
//  Shape factories  --  return a configured shape by value (no drawing)
// ---------------------------------------------------------------------------

// Center-anchored circle. `center` is the visual center of the disc.
sf::CircleShape makeCircle(sf::Vector2f center, float radius, sf::Color fill,
                           sf::Color outline = sf::Color::Transparent,
                           float outlineThickness = 0.f);

// Center-anchored axis-aligned rectangle. `center` is the box center.
sf::RectangleShape makeRectangle(sf::Vector2f center, sf::Vector2f size,
                                 sf::Color fill,
                                 sf::Color outline = sf::Color::Transparent,
                                 float outlineThickness = 0.f);

// Triangle from three explicit world-space vertices.
sf::ConvexShape makeTriangle(sf::Vector2f p1, sf::Vector2f p2, sf::Vector2f p3,
                             sf::Color fill,
                             sf::Color outline = sf::Color::Transparent,
                             float outlineThickness = 0.f);

// A line segment a->b, rendered as a thin rotated rectangle of the given
// thickness. Degenerate (a == b) input is handled without producing NaN.
sf::RectangleShape makeLine(sf::Vector2f a, sf::Vector2f b, sf::Color color,
                            float thickness = 2.f);

// ---------------------------------------------------------------------------
//  Convenience wrappers  --  build + draw in one call
// ---------------------------------------------------------------------------

void drawCircle(sf::RenderTarget& target, sf::Vector2f center, float radius,
                sf::Color fill,
                sf::Color outline = sf::Color::Transparent,
                float outlineThickness = 0.f);

void drawRectangle(sf::RenderTarget& target, sf::Vector2f center,
                   sf::Vector2f size, sf::Color fill,
                   sf::Color outline = sf::Color::Transparent,
                   float outlineThickness = 0.f);

void drawTriangle(sf::RenderTarget& target, sf::Vector2f p1, sf::Vector2f p2,
                  sf::Vector2f p3, sf::Color fill,
                  sf::Color outline = sf::Color::Transparent,
                  float outlineThickness = 0.f);

void drawLine(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b,
              sf::Color color, float thickness = 2.f);

// A small filled dot -- handy for debugging positions. `size` is its radius.
void drawPoint(sf::RenderTarget& target, sf::Vector2f position,
               sf::Color color, float size = 3.f);

}  // namespace Draw
