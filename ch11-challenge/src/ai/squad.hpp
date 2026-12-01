#pragma once
// The blackboard of a squad: what the players of a team know TOGETHER. When a player
// sees a rival, it writes it down here (report); its mates read it when they think
// (best_for), even if they do not see that rival themselves. A rival seen JUST NOW is
// a MARK: a mate with no wall in between can shoot there without seeing it (its view
// is shorter than its shot). That is what makes a squad beat players on their own.
//
// What is shared is KNOWLEDGE (where the rivals were seen), never the execution of
// the tree: each player keeps its own BtMemory.
//
// Its memory is made like the one of the EntityManager and the BallPool: a few places
// that are always there, and each one is free or in use.
#include <array>
#include <cstdint>
#include <man/entity_ref.hpp>
#include <man/man_entity.hpp>
#include <utils/vec2.hpp>

// A rival, seen by somebody of the squad
struct Sighting {
   EntityRef     who{};       // which rival (not where it is in memory: Entity*)
   Vec2          where{};     // where it was
   std::uint32_t tick{};      // when

   // A place of the blackboard is free when it holds the sighting of nobody
   [[nodiscard]] constexpr bool used() const { return who.index != EntityRef::NOBODY; }
};

inline constexpr std::size_t   MAX_SIGHTINGS{ 4 };     // a team has 4 players
inline constexpr std::uint32_t FORGET_TICKS{ 240 };    // older than 4 s: forgotten

struct Blackboard {
   // The places, always there. The ones that are not used hold Sighting{}
   std::array<Sighting, MAX_SIGHTINGS> sightings{};

   // A player saw a rival. If the blackboard already has that rival (the same who),
   // its sighting is brought up to date. If not, it goes to the first free place; if
   // there is none, it takes the place of the OLDEST sighting (the lowest tick; a
   // tie: the first one) (ai/squad_report.cpp)
   void report(Sighting const& s);
   // The sightings older than FORGET_TICKS are forgotten: their places are free again
   // (ai/squad_forget.cpp)
   void forget(std::uint32_t now);
   // The sightings of rivals that no longer exist (EntityManager::get gives nullptr)
   // are forgotten too: it returns how many (ai/squad_gone.cpp)
   std::size_t forget_gone(EntityManager const& EM);
   // The sighting a player at me should go for: the most recent (the greatest tick).
   // A tie: the nearest to me, and then the first one. None: nullptr
   // (ai/squad_best.cpp)
   [[nodiscard]] Sighting const* best_for(Vec2 me) const;

   // How many places are in use
   [[nodiscard]] std::size_t count() const {
      std::size_t n{};
      for (Sighting const& s : sightings) {
         if (s.used()) { n += 1; }
      }
      return n;
   }
};

// A mark: a sighting that is new (at most MARK_TICKS old), within the shot of a player
// at me (BALL_SPEED * BALL_TICKS), and that I see clearly (clear_view: no wall in
// between). A mate can shoot there without seeing the rival (ai/squad_mark.cpp)
[[nodiscard]] bool is_mark(Sighting const& s, Vec2 me, std::uint32_t now, bool clear_view);
