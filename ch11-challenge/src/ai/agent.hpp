#pragma once
// What a player decides with, and what it decides: what it knows of the game when it
// thinks (Percept), its numbers (Profile) and what it does until it thinks again
// (Order). Both teams use the same three types.
#include <cstdint>
#include <string_view>
#include <utils/vec2.hpp>

// What a player knows when it thinks: a snapshot, filled in by the game
// (sys/ai_perceive.cpp). The tree only looks at this: never at the game itself
struct Percept {
   Vec2 me{};                 // where it is
   bool loaded{};             // it can shoot now (it has reloaded)
   Vec2 spot{};               // its place in the zone (each player has its own)
   Vec2 enemy_side{};         // where the rivals come from: their base

   // What it sees itself: a rival in front of it (CONE), near enough (SIGHT) and with
   // no wall in between. Very near (HEAR), it does not need to look
   bool sees_rival{};
   Vec2 rival{};              // the nearest one it sees

   // What its squad knows (its blackboard: ai/squad.hpp)
   bool squad_knows{};        // a rival seen by the squad, near it (ALERT_RANGE)
   Vec2 alert{};              //   where: the best sighting for it (best_for)
   bool marked{};             // that rival was seen JUST NOW (MARK_TICKS), within its
   Vec2 mark{};               //   shot and with no wall in between: it can shoot there
};

// The numbers of a player: the same tree, other numbers.
// The table of profiles is in ai/players.cpp
struct Profile {
   std::string_view name;
   float            walk;          // pixels per tick
   std::int32_t     think_every;   // P: ticks between two thoughts
   int              spread;        // degrees: its shots go off this much, at most
};

// What the tree says the player has to do. It goes on doing it, every tick, until it
// thinks again: the AI system does it (sys/ai_act.cpp)
struct Order {
   std::string_view doing{};       // what it is doing: the text of the leaf (the HUD)
   Vec2             to{};          // where it goes
   float            speed{};       // pixels per tick (0: it stays where it is)
   bool             shoot{};       // ONE shot at aim, as soon as it can (once)
   Vec2             aim{};
   Vec2             look{};        // where it looks ({0, 0}: where it walks)
};
