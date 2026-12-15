#pragma once
// Humanity: what makes a bot feel like a person who plays, not like a machine. A person
// gets tired, reacts later when tired, and is more or less sure of itself.
//   - FATIGUE (0-10000, in hundredths of %): it grows with the effort (strike, shot,
//     jump, walking) and goes down when the fighter rests. It does not change what the body
//     can do: it changes how the BRAIN works (it thinks later, it reacts later)
//   - MOOD (0-100, the confidence): from the stocks and the damage of both
//   - the CPU LEVEL: the same fighter, played by a beginner or by an expert
#include <array>
#include <cstdint>
#include <ai/agent.hpp>

// What the fighter did this tick: the effort. The most tiring one is the one that counts
enum class Effort : std::uint8_t { Rest, Idle, Walk, Jump, Shot, Strike };

inline constexpr std::int32_t FATIGUE_MAX{ 10000 };

// The fatigue after one tick of that effort, between 0 and FATIGUE_MAX
// (ai/humanity_fatigue.cpp)
[[nodiscard]] std::int32_t fatigue_after(std::int32_t fatigue, Effort effort);

// A profile with its fatigue (0-100) on: P and R grow with it (ai/humanity_tired.cpp)
[[nodiscard]] Profile tired(Profile const& base, std::int32_t fatigue);

// The confidence, from 0 to 100: it goes up with the stocks it leads by and with the
// damage of the rival, and down with its own damage (ai/humanity_mood.cpp)
[[nodiscard]] std::int32_t mood(std::int32_t stocks, std::int32_t rival_stocks
                              , std::int32_t damage, std::int32_t rival_damage);

// The CPU level, from 1 (a beginner) to 9 (an expert): the numbers that change
struct LevelMod {
   std::int32_t think_add{};    // ticks more between two thoughts
   std::int32_t react_add{};    // ticks more to react
   std::int32_t walk_pct{};     // its speed, in %
};
inline constexpr std::int32_t MIN_LEVEL{ 1 };
inline constexpr std::int32_t MAX_LEVEL{ 9 };
extern std::array<LevelMod, 9> const LEVELS;

// The profile of a fighter that plays at that level: P and R never pass MAX_THINK and
// MAX_REACT (ai/profile_level.cpp)
[[nodiscard]] Profile apply_level(Profile const& base, std::int32_t level);
