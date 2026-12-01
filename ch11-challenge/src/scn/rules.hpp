#pragma once
// The rules of the game: every number the systems use, in one place.
// The library (lib/libarena.a) was compiled with these numbers: if you change one
// here, the parts of the engine inside the library keep the old one.
#include <cstdint>
#include <utils/box.hpp>

inline constexpr float ARENA_W        { 960.0f };
inline constexpr float ARENA_H        { 720.0f };
inline constexpr Box   ARENA          { { 0.0f, 0.0f }, { ARENA_W, ARENA_H } };

// The match: two teams of 4. A team scores a point every tick it is alone in the zone
inline constexpr int   TEAMS          {   2 };
inline constexpr int   PER_TEAM       {   4 };
inline constexpr int   MAX_PLAYERS    { TEAMS * PER_TEAM };
inline constexpr int   WIN_POINTS     { 1800 };     // 30 s alone in the zone: it wins
inline constexpr std::uint32_t MATCH_TICKS{ 10800 }; // 3 minutes at most

// The players
inline constexpr float PLAYER_RADIUS  {  12.0f };
inline constexpr std::int32_t HEALTH  {   2 };      // two hits and it is out
inline constexpr std::int32_t RESPAWN_TICKS{ 240 }; // out: back at its base in 4 s
inline constexpr float SIGHT          { 260.0f };   // it sees a rival this close
inline constexpr std::uint32_t MARK_TICKS{ 12 };   // a sighting this new: a mark
inline constexpr int   CONE           { 100 };      //   and this wide (degrees)
inline constexpr float HEAR           {  90.0f };   // closer than this: it hears it
inline constexpr float ALERT_RANGE    { 350.0f };   // a sighting farther: not for it
inline constexpr float CLOSE          { 180.0f };   // fighting: closer, it backs away
inline constexpr float FAR            { 320.0f };   //   and farther, it comes closer
inline constexpr float ARRIVE_DIST    {  10.0f };   // closer than this: it has arrived
inline constexpr std::int32_t MAX_THINK{ 64 };      // the slowest: once every 64 ticks
inline constexpr float TURN_STEP      {   0.04f };  // looking around: radians a tick

// The paint balls
inline constexpr float BALL_RADIUS    {   4.0f };
inline constexpr float BALL_SPEED     {   6.0f };   // pixels per tick
inline constexpr std::int32_t BALL_TICKS{ 75 };     // then it falls: 450 pixels
inline constexpr std::int32_t RELOAD_TICKS{ 30 };   // a shot every half second
inline constexpr int PULSE            {  48 };      // the aim sways: a whole sweep, 0.8 s
