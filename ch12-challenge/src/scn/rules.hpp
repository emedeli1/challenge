#pragma once
// The rules of the game: every number the systems use, in one place.
// The library (lib/libarena.a) was compiled with these numbers: if you change one
// here, the parts of the engine inside the library keep the old one.
#include <cstdint>
#include <utils/box.hpp>

// The field: VIEW is what the camera shows. A fighter that leaves BLAST, a little beyond
// it, is knocked out
inline constexpr Box   VIEW    { { 80.0f, 60.0f }, { 880.0f, 560.0f } };
inline constexpr Box   BLAST   { { -40.0f, -60.0f }, { 1000.0f, 680.0f } };

// The match: two fighters, three stocks each. It ends when one has none left, or after
// MATCH_TICKS: then the one with more stocks wins, and a tie goes to whoever has less
// damage
inline constexpr int   SIDES           {   2 };
inline constexpr int   STOCKS          {   3 };
inline constexpr std::uint32_t MATCH_TICKS{ 7200 };      // 2 minutes at most
inline constexpr std::int32_t RESPAWN_TICKS{ 90 };       // out: back in 1.5 s...
inline constexpr std::int32_t SHIELD_TICKS { 120 };      // ...and untouchable for 2 s

// The fighters
inline constexpr float FIGHTER_W       {  24.0f };
inline constexpr float FIGHTER_H       {  44.0f };
inline constexpr float GRAVITY         {   0.5f };       // pixels per tick, each tick
inline constexpr float MAX_FALL        {   9.0f };
inline constexpr float JUMP_SPEED      {   9.2f };       // from the ground: 85 pixels
inline constexpr float AIR_JUMP_SPEED  {   8.4f };       // the second jump, in the air
inline constexpr int   MAX_JUMPS       {   2 };
inline constexpr float STUN_DRAG       {   0.97f };      // a fighter sent flying slows down

// The strike (close, strong): it commits the fighter for STRIKE_TICKS ticks, and it
// touches in the ticks STRIKE_FROM to STRIKE_TO. It is a hit box in front of it
inline constexpr std::int32_t STRIKE_TICKS   { 16 };
inline constexpr std::int32_t STRIKE_FROM    {  5 };
inline constexpr std::int32_t STRIKE_TO      {  8 };
inline constexpr std::int32_t STRIKE_COOLDOWN{ 12 };
inline constexpr float STRIKE_REACH    {  40.0f };       // from the edge of the body
inline constexpr float STRIKE_HEIGHT   {  36.0f };
inline constexpr std::int32_t STRIKE_DAMAGE  {   9 };    // percent
inline constexpr float STRIKE_KB_BASE  {   3.5f };       // launch speed, pixels per tick
inline constexpr float STRIKE_KB_GROW  {  12.0f };       //   plus this at 100% damage

// The shot (far, weak): an orb that flies ORB_TICKS ticks. It commits the fighter too
inline constexpr std::int32_t SHOT_TICKS     {  10 };
inline constexpr std::int32_t SHOT_AT        {   6 };    // the orb is born in this tick
inline constexpr std::int32_t SHOT_COOLDOWN  {  40 };
inline constexpr float ORB_RADIUS      {   6.0f };
inline constexpr float ORB_SPEED       {   5.0f };
inline constexpr std::int32_t ORB_TICKS      {  70 };    // 350 pixels
inline constexpr std::int32_t ORB_DAMAGE     {   4 };
inline constexpr float ORB_KB_BASE     {   2.0f };
inline constexpr float ORB_KB_GROW     {   4.0f };

// Being hit: the launch is UP and away from the one that hit. Its stun, in ticks, is
// STUN_BASE plus STUN_PER_KB for each pixel per tick of the launch
inline constexpr float LAUNCH_UP       {   0.55f };      // how much of the launch goes up
inline constexpr std::int32_t STUN_BASE      {   8 };
inline constexpr float STUN_PER_KB     {   1.4f };

// The heal item: it appears on the stage and heals when a fighter touches it
inline constexpr std::int32_t HEAL_AMOUNT    {  30 };    // percent of damage it removes
inline constexpr std::int32_t ITEM_TICKS     { 900 };    // then it disappears
inline constexpr std::int32_t ITEM_EVERY     { 1100 };   // one every so many ticks...
inline constexpr std::int32_t ITEM_FIRST     {  700 };   // ...the first one at this tick
inline constexpr float ITEM_SIZE       {  22.0f };

// The AI
inline constexpr float ARRIVE_BAND     {   4.0f };       // closer than this to its x: arrived
inline constexpr std::int32_t REACH_AI{  52 };       // the AI strikes from this far (x)
inline constexpr std::int32_t REACH_DY{  28 };       //   and at this height (y)
inline constexpr std::int32_t SHOT_MIN{  60 };       // it shoots from this far...
inline constexpr std::int32_t SHOT_MAX{ 340 };       // ...up to this far
inline constexpr std::int32_t SAFE_DIST{ 260 };       // farther than this: it is safe
inline constexpr std::int32_t MAX_THINK{  64 };          // the slowest: once every 64 ticks
inline constexpr std::int32_t MAX_REACT{  60 };          // the slowest to react: 60 ticks
