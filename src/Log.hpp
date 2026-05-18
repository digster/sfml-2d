// =============================================================================
//  Log.hpp  --  Minimal, dependency-free, header-only leveled logger.
// =============================================================================
//
//  Why header-only?
//    - No extra object file / Makefile wiring.
//    - Calls below the active level compile down to almost nothing.
//
//  Usage:
//      #include "Log.hpp"
//      Log::setLevel(Log::Level::Debug);   // optional; default is Info
//      Log::info("window created");
//      Log::error("failed to load asset");
//
//  All output goes to std::cerr (unbuffered, separate from program stdout) in
//  the form:  [LEVEL] message
// =============================================================================

#pragma once

#include <iostream>
#include <string_view>

namespace Log {

// Severity levels, ordered from most to least verbose. A message is printed
// only if its level is >= the currently active minimum level.
enum class Level { Debug = 0, Info = 1, Warn = 2, Error = 3 };

namespace detail {
// C++17 `inline` variable: a single shared definition across all translation
// units that include this header (no ODR violation, no .cpp needed).
inline Level g_minLevel = Level::Info;

inline std::string_view tag(Level level) {
    switch (level) {
        case Level::Debug: return "DEBUG";
        case Level::Info:  return "INFO ";
        case Level::Warn:  return "WARN ";
        case Level::Error: return "ERROR";
    }
    return "?????";
}

// Single choke point: every level-specific helper funnels through here so the
// formatting and the level check live in exactly one place.
inline void write(Level level, std::string_view msg) {
    if (level < g_minLevel) return;          // filtered out -- do nothing
    std::cerr << '[' << tag(level) << "] " << msg << '\n';
}
}  // namespace detail

// Change the minimum level that will be printed (e.g. enable Debug spam).
inline void setLevel(Level level) { detail::g_minLevel = level; }

// Read the current minimum level (handy for tests / conditional work).
inline Level level() { return detail::g_minLevel; }

// Convenience entry points -- one per severity.
inline void debug(std::string_view msg) { detail::write(Level::Debug, msg); }
inline void info (std::string_view msg) { detail::write(Level::Info,  msg); }
inline void warn (std::string_view msg) { detail::write(Level::Warn,  msg); }
inline void error(std::string_view msg) { detail::write(Level::Error, msg); }

}  // namespace Log
