#pragma once
// The stage: one big platform that holds, and two small ones that only hold from above
// (you go up through them and land on them). It is symmetric: the right half is the left
// half in a mirror, so no side has a better place.
//
//                     ┌─────┐              ┌─────┐
//                     │soft │              │soft │          y = 315
//         ┌───────────┴─────┴──────────────┴─────┴────────┐
//         │                  main                          │  y = 390
//         └────────────────────────────────────────────────┘
//        x = 250                                        x = 710
//
// Anything that falls under the main platform and leaves the field is knocked out.
#include <array>
#include <utils/vec2.hpp>

// A platform: its top left corner, width and height
struct Platform { float x, y, w, h; };

inline constexpr Platform MAIN_STAGE{ 250, 390, 460, 40 };
inline constexpr std::array<Platform, 2> SOFT_STAGE {{
     { 290, 315, 120, 10 }
   , { 550, 315, 120, 10 }
}};

inline constexpr float STAGE_LEFT { MAIN_STAGE.x };
inline constexpr float STAGE_RIGHT{ MAIN_STAGE.x + MAIN_STAGE.w };
inline constexpr float STAGE_TOP  { MAIN_STAGE.y };
inline constexpr float STAGE_MID  { MAIN_STAGE.x + MAIN_STAGE.w / 2 };

// Where each fighter starts (centre of its body), and where it comes back from
inline constexpr std::array<Vec2, 2> STARTS {{ { 380, 368 }, { 580, 368 } }};
inline constexpr Vec2 RESPAWN_AT{ 480, 60 };

// The places where the heal item can appear (the centre of the item)
inline constexpr std::array<Vec2, 5> ITEM_SPOTS {{
     { 330, 370 }, { 480, 370 }, { 630, 370 }       // on the main platform
   , { 350, 296 }, { 610, 296 }                      // on the small ones
}};
