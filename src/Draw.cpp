// =============================================================================
//  Draw.cpp  --  Implementation of the Draw helpers (see Draw.hpp for the API).
// =============================================================================

#include "Draw.hpp"

#include <SFML/System/Angle.hpp>

#include <algorithm>  // std::swap
#include <cmath>      // std::atan2, std::hypot

namespace Draw {

// ---------------------------------------------------------------------------
//  Math helpers
// ---------------------------------------------------------------------------

float distance(sf::Vector2f a, sf::Vector2f b) {
    // std::hypot avoids intermediate overflow that a naive sqrt(dx*dx+dy*dy)
    // could hit, and returns exactly 0 for identical points (no NaN).
    return std::hypot(b.x - a.x, b.y - a.y);
}

float lerp(float a, float b, float t) {
    // Form chosen so that t == 1 returns *exactly* b (the a + t*(b-a) form can
    // be off by one ULP at the endpoint).
    return a + t * (b - a);
}

sf::Vector2f lerp(sf::Vector2f a, sf::Vector2f b, float t) {
    return {lerp(a.x, b.x, t), lerp(a.y, b.y, t)};
}

float clamp(float v, float lo, float hi) {
    // Defensive: std::clamp is undefined behavior when lo > hi. We instead
    // normalize the interval so callers can't trip that landmine.
    if (lo > hi) std::swap(lo, hi);
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// ---------------------------------------------------------------------------
//  Internal helper: apply the common fill/outline styling to any shape.
//  Templated because CircleShape / RectangleShape / ConvexShape share the
//  setter names but have no common base exposing them.
// ---------------------------------------------------------------------------
namespace {
template <typename Shape>
void style(Shape& shape, sf::Color fill, sf::Color outline, float thickness) {
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(thickness);
}
}  // namespace

// ---------------------------------------------------------------------------
//  Shape factories
// ---------------------------------------------------------------------------

sf::CircleShape makeCircle(sf::Vector2f center, float radius, sf::Color fill,
                           sf::Color outline, float outlineThickness) {
    sf::CircleShape circle(radius);
    // A circle's local bounds span [0, 2*radius]; moving the origin to its
    // middle makes `setPosition` place the visual center, not the corner.
    circle.setOrigin({radius, radius});
    circle.setPosition(center);
    style(circle, fill, outline, outlineThickness);
    return circle;
}

sf::RectangleShape makeRectangle(sf::Vector2f center, sf::Vector2f size,
                                 sf::Color fill, sf::Color outline,
                                 float outlineThickness) {
    sf::RectangleShape rect(size);
    rect.setOrigin(size / 2.f);  // center-anchored (see header note)
    rect.setPosition(center);
    style(rect, fill, outline, outlineThickness);
    return rect;
}

sf::ConvexShape makeTriangle(sf::Vector2f p1, sf::Vector2f p2, sf::Vector2f p3,
                             sf::Color fill, sf::Color outline,
                             float outlineThickness) {
    sf::ConvexShape tri;
    tri.setPointCount(3);
    // Points are given in world space; position/origin stay at {0,0} so the
    // vertices land exactly where the caller specified.
    tri.setPoint(0, p1);
    tri.setPoint(1, p2);
    tri.setPoint(2, p3);
    style(tri, fill, outline, outlineThickness);
    return tri;
}

sf::RectangleShape makeLine(sf::Vector2f a, sf::Vector2f b, sf::Color color,
                            float thickness) {
    const float length = distance(a, b);

    sf::RectangleShape line({length, thickness});
    // Origin on the left edge, vertically centered, so the rectangle is
    // centered on the a->b path and pivots around endpoint `a`.
    line.setOrigin({0.f, thickness / 2.f});
    line.setPosition(a);

    // atan2(0, 0) is well-defined (returns 0), so a degenerate zero-length
    // line yields rotation 0 and a zero-width rect -- no NaN, nothing drawn.
    const float angle = std::atan2(b.y - a.y, b.x - a.x);
    line.setRotation(sf::radians(angle));

    line.setFillColor(color);
    return line;
}

// ---------------------------------------------------------------------------
//  Convenience wrappers
// ---------------------------------------------------------------------------

void drawCircle(sf::RenderTarget& target, sf::Vector2f center, float radius,
                sf::Color fill, sf::Color outline, float outlineThickness) {
    target.draw(makeCircle(center, radius, fill, outline, outlineThickness));
}

void drawRectangle(sf::RenderTarget& target, sf::Vector2f center,
                   sf::Vector2f size, sf::Color fill, sf::Color outline,
                   float outlineThickness) {
    target.draw(makeRectangle(center, size, fill, outline, outlineThickness));
}

void drawTriangle(sf::RenderTarget& target, sf::Vector2f p1, sf::Vector2f p2,
                  sf::Vector2f p3, sf::Color fill, sf::Color outline,
                  float outlineThickness) {
    target.draw(makeTriangle(p1, p2, p3, fill, outline, outlineThickness));
}

void drawLine(sf::RenderTarget& target, sf::Vector2f a, sf::Vector2f b,
              sf::Color color, float thickness) {
    target.draw(makeLine(a, b, color, thickness));
}

void drawPoint(sf::RenderTarget& target, sf::Vector2f position,
               sf::Color color, float size) {
    target.draw(makeCircle(position, size, color));
}

}  // namespace Draw
