// =============================================================================
//  test_draw.cpp  --  Dependency-free unit tests for the pure Draw helpers.
//
//  No test framework: a ~20-line assert harness keeps `make test` install-free
//  (honoring the "tests for every new project" rule without pulling Catch2).
//
//  These tests construct shapes and assert on their GETTERS. They never open a
//  window, so they run fine headless / over SSH / in CI.
// =============================================================================

#include "../src/Draw.hpp"

#include <SFML/System/Angle.hpp>

#include <cmath>
#include <iostream>

// --- Minimal harness --------------------------------------------------------
namespace {
int g_failures = 0;

void check(bool cond, const char* expr, int line) {
    if (cond) return;
    std::cerr << "  FAIL (line " << line << "): " << expr << '\n';
    ++g_failures;
}

bool approx(float a, float b, float eps = 1e-3f) {
    return std::fabs(a - b) <= eps;
}
}  // namespace

#define CHECK(cond) check((cond), #cond, __LINE__)

// --- Tests ------------------------------------------------------------------

static void test_color() {
    const sf::Color c = Draw::rgb(10, 20, 30);
    CHECK(c.r == 10 && c.g == 20 && c.b == 30 && c.a == 255);

    const sf::Color t = Draw::rgba(1, 2, 3, 4);
    CHECK(t.r == 1 && t.g == 2 && t.b == 3 && t.a == 4);
}

static void test_distance() {
    CHECK(approx(Draw::distance({0.f, 0.f}, {0.f, 0.f}), 0.f));   // identical
    CHECK(approx(Draw::distance({0.f, 0.f}, {3.f, 4.f}), 5.f));   // 3-4-5
}

static void test_lerp() {
    CHECK(Draw::lerp(0.f, 10.f, 0.f) == 0.f);     // exact endpoint
    CHECK(Draw::lerp(0.f, 10.f, 1.f) == 10.f);    // exact endpoint
    CHECK(approx(Draw::lerp(0.f, 10.f, 0.5f), 5.f));
    CHECK(approx(Draw::lerp(0.f, 10.f, 2.f), 20.f));   // extrapolation allowed

    const sf::Vector2f v = Draw::lerp({0.f, 0.f}, {10.f, 20.f}, 0.5f);
    CHECK(approx(v.x, 5.f) && approx(v.y, 10.f));
}

static void test_clamp() {
    CHECK(Draw::clamp(5.f, 0.f, 10.f) == 5.f);    // inside
    CHECK(Draw::clamp(-1.f, 0.f, 10.f) == 0.f);   // below
    CHECK(Draw::clamp(99.f, 0.f, 10.f) == 10.f);  // above
    CHECK(Draw::clamp(5.f, 10.f, 0.f) == 5.f);    // lo > hi -> bounds swapped
}

static void test_make_circle() {
    const sf::CircleShape c =
        Draw::makeCircle({100.f, 200.f}, 30.f, Draw::rgb(255, 0, 0));
    CHECK(approx(c.getRadius(), 30.f));
    CHECK(approx(c.getPosition().x, 100.f) &&
          approx(c.getPosition().y, 200.f));
    // Center-anchored: origin must be {radius, radius}.
    CHECK(approx(c.getOrigin().x, 30.f) && approx(c.getOrigin().y, 30.f));
    CHECK(c.getFillColor() == sf::Color(255, 0, 0));
    CHECK(c.getOutlineColor() == sf::Color::Transparent);  // default
}

static void test_make_rectangle() {
    const sf::RectangleShape r = Draw::makeRectangle(
        {50.f, 60.f}, {200.f, 100.f}, Draw::rgb(0, 255, 0));
    CHECK(approx(r.getSize().x, 200.f) && approx(r.getSize().y, 100.f));
    CHECK(approx(r.getPosition().x, 50.f) &&
          approx(r.getPosition().y, 60.f));
    // Center-anchored: origin must be half the size.
    CHECK(approx(r.getOrigin().x, 100.f) && approx(r.getOrigin().y, 50.f));
}

static void test_make_triangle() {
    const sf::ConvexShape t = Draw::makeTriangle(
        {0.f, 0.f}, {10.f, 0.f}, {5.f, 8.f}, Draw::rgb(0, 0, 255));
    CHECK(t.getPointCount() == 3);
    CHECK(approx(t.getPoint(0).x, 0.f)  && approx(t.getPoint(0).y, 0.f));
    CHECK(approx(t.getPoint(1).x, 10.f) && approx(t.getPoint(1).y, 0.f));
    CHECK(approx(t.getPoint(2).x, 5.f)  && approx(t.getPoint(2).y, 8.f));
    // Vertices are world-space: no position offset applied.
    CHECK(approx(t.getPosition().x, 0.f) &&
          approx(t.getPosition().y, 0.f));
}

static void test_make_line() {
    // Horizontal line: length 10, rotation 0.
    const sf::RectangleShape h =
        Draw::makeLine({0.f, 0.f}, {10.f, 0.f}, Draw::rgb(1, 1, 1), 4.f);
    CHECK(approx(h.getSize().x, 10.f));
    CHECK(approx(h.getSize().y, 4.f));
    CHECK(approx(h.getRotation().asDegrees(), 0.f));

    // Vertical line should be rotated 90 degrees.
    const sf::RectangleShape v =
        Draw::makeLine({0.f, 0.f}, {0.f, 10.f}, Draw::rgb(1, 1, 1), 4.f);
    CHECK(approx(v.getRotation().asDegrees(), 90.f));

    // Degenerate zero-length line: must NOT produce NaN anywhere.
    const sf::RectangleShape z =
        Draw::makeLine({7.f, 7.f}, {7.f, 7.f}, Draw::rgb(1, 1, 1), 4.f);
    CHECK(approx(z.getSize().x, 0.f));
    CHECK(!std::isnan(z.getRotation().asDegrees()));
    CHECK(!std::isnan(z.getPosition().x) && !std::isnan(z.getPosition().y));
}

int main() {
    std::cout << "Running Draw tests...\n";

    test_color();
    test_distance();
    test_lerp();
    test_clamp();
    test_make_circle();
    test_make_rectangle();
    test_make_triangle();
    test_make_line();

    if (g_failures == 0) {
        std::cout << "All tests passed.\n";
        return 0;
    }
    std::cerr << g_failures << " check(s) failed.\n";
    return 1;
}
