#pragma once
// Utility: every option has a SCORE, a number that says how worth it is now, and the
// fighter does the option with the highest one.
//
// A score is made of CONSIDERATIONS. Each one looks at ONE thing the fighter knows (an
// Input: the distance to the rival, its own damage...) and turns it into a number from
// 0 to 100 with a CURVE: "how much does this matter?". The score is the weight of the
// profile times all its considerations, so one that is 0 vetoes the option:
//
//      score = weight x curve1(input1) x curve2(input2) x ...      (each one in %)
//
// The scores of the options are DATA (a table, ai/utility_scores.cpp), as the trees
// are: changing how a fighter weighs its options is changing numbers, not code.
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <ai/agent.hpp>

//-----------------------------------------------------------------------------
// A curve: from a number of the game to a number from 0 to 100
//   Linear     a straight line from (x0, y0) to (x1, y1); before x0 it is y0, after x1
//              it is y1 (it is "clamped"). If y0 > y1 it goes down
//   Quadratic  the same, but bent: it starts slowly and ends fast (the fraction of the
//              way, squared)
//   Step       y0 while x < x0; from x0 on, y1. (x1 is not used)
//   A Linear or a Quadratic with x0 == x1 has no ramp: it is a step too
//-----------------------------------------------------------------------------
enum class CurveKind : std::uint8_t { Linear, Quadratic, Step };

struct Curve {
   CurveKind    kind{};
   std::int32_t x0{}, y0{}, x1{}, y1{};
};

// The value of a curve at x (ai/utility_curve.cpp)
[[nodiscard]] std::int32_t curve_value(Curve const& c, std::int32_t x);

//-----------------------------------------------------------------------------
// What a consideration looks at: a number of what the fighter knows
//-----------------------------------------------------------------------------
enum class Input : std::uint8_t {
   Distance, Height, MyDamage, RivalDamage, Fatigue, ItemDist, MyEdge, RivalEdge
 , Confidence
};

// The number of an Input, in its own unit (pixels, %...) (ai/utility_input.cpp)
[[nodiscard]] std::int32_t input_value(Input in, Percept const& p);

struct Consideration {
   Input input{};
   Curve curve{};
};

//-----------------------------------------------------------------------------
// The score of an option: its text, which weight of the profile it uses, and its
// considerations (a view of a table of static storage)
//-----------------------------------------------------------------------------
struct ScoreDef {
   std::string_view                     text{};
   Opt                                  opt{};
   std::span<Consideration const>       considerations{};
};

// How much an option is worth now: from 0 up (ai/utility_score.cpp)
[[nodiscard]] std::int32_t score_of(ScoreDef const& def, Percept const& p
                                  , Profile const& prof);

// The table of scores: a node of the tree names one by its number
enum Score : std::uint8_t { S_FIGHT, S_ZONE, S_CENTRE, S_HEAL, S_REST };
extern std::array<ScoreDef, 5> const SCORES;

//-----------------------------------------------------------------------------
// The choice: the option with the highest score. The one the fighter is already doing
// gets HYSTERESIS more (if it is worth anything): it does not change its mind for a
// point. A tie: the LAST one. Every score 0: NONE (ai/utility_choose.cpp)
//-----------------------------------------------------------------------------
inline constexpr std::int32_t HYSTERESIS{ 10 };
inline constexpr std::int32_t MIN_SCORE{ 8 };       // under this, an option is worth 0
inline constexpr std::size_t  NONE{ 32 };           // no option

[[nodiscard]] std::size_t choose(std::span<std::int32_t const> scores, std::size_t doing);
