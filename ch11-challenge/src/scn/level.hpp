#pragma once
// The field: walls, the zone in the middle, the two bases and where everyone starts.
// It is symmetric: the right half is the left half in a mirror, so no team has a
// better side.
#include <array>
#include <utils/vec2.hpp>

// The walls of the left half: top left corner, width and height. The right half is
// made from them (scene_game.cpp), and the crate in the middle is on its own
struct Wall { float x, y, w, h; };
inline constexpr std::array<Wall, 5> HALF_WALLS {{
     { 230, 140,  36, 130 }          // cover, top
   , { 230, 450,  36, 130 }          // cover, bottom
   , { 120, 320,  30,  80 }          // in front of the base
   , { 350,  60, 110,  30 }          // a long crate, top
   , { 350, 630, 110,  30 }          // a long crate, bottom
}};
inline constexpr Wall MIDDLE_CRATE{ 462, 342, 36, 36 };

// The zone: the square in the middle that both teams want
inline constexpr Vec2 ZONE_POS { 480, 360 };
inline constexpr Vec2 ZONE_SIZE{ 200, 200 };

// The bases: where each team starts, and comes back after it is out
inline constexpr std::array<Vec2, 2> BASES {{ {  50, 360 }, { 910, 360 } }};
inline constexpr Vec2 BASE_SIZE{ 70, 300 };

// Where the players of the blue team start: number 0-3. The red ones, in a mirror
inline constexpr std::array<Vec2, 4> BLUE_STARTS {{
     { 45, 255 }, { 55, 325 }, { 55, 395 }, { 45, 465 }
}};
// Each player's place in the zone (blue; the red ones, in a mirror)
inline constexpr std::array<Vec2, 4> BLUE_SPOTS {{
     { 415, 300 }, { 440, 400 }, { 420, 330 }, { 405, 430 }
}};

// The mirror: the same point on the other half of the field
[[nodiscard]] constexpr Vec2 mirror(Vec2 p) { return { 960.0f - p.x(), p.y() }; }
