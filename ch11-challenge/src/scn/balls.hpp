#pragma once
// The paint balls, in a POOL. A ball lives a second or so: it is shot, it flies and it
// hits someone or falls. They are many, and short-lived: they are not entities, and
// they never ask the heap for memory.
//
// The pool is an array of MAX_BALLS slots that exists all along the match. A slot
// holds a ball or nothing (std::optional<Ball>). The memory of a slot is always there;
// the BALL OBJECT is not:
//   alloc     the lifetime of a new ball begins in the LAST free slot
//   release   the lifetime of that ball ends, and the slot is free for another
// Like the slots of the EntityManager, and like man_entity_alloc of the Game Boy: the
// memory stays, and the objects in it change.
#include <array>
#include <cstdint>
#include <optional>
#include <scn/rules.hpp>
#include <utils/box.hpp>
#include <utils/vec2.hpp>

struct Ball {
   Vec2         pos{};
   Vec2         vel{};          // pixels per tick
   std::uint8_t team{};         // who shot it: it only paints the other team
   std::int32_t ticks{};        // ticks until it falls
};

inline constexpr std::size_t MAX_BALLS{ 32 };

// The box of a ball: where it touches walls and players
[[nodiscard]] inline Box ball_box(Ball const& b) {
   return { b.pos - Vec2{ BALL_RADIUS, BALL_RADIUS }, b.pos + Vec2{ BALL_RADIUS, BALL_RADIUS } };
}

struct BallPool {
   // A new ball, a copy of b, in the last free slot: a pointer to it. No free slot:
   // nullptr, and the shot is lost (scn/balls_pool.cpp)
   [[nodiscard]] Ball* alloc(Ball const& b);
   // The ball at slot i ends: its slot is free (scn/balls_pool.cpp)
   void release(std::size_t i);

   // Every ball in the air, with the number of its slot. A ball may be released while
   // walking: its slot is emptied, and nothing moves
   void for_each(auto&& process) {
      for (std::size_t i{}; i < slots_.size(); i += 1) {
         if (slots_[i].has_value()) { process(i, *slots_[i]); }
      }
   }
   void for_each(auto&& process) const {
      for (std::size_t i{}; i < slots_.size(); i += 1) {
         if (slots_[i].has_value()) { process(i, *slots_[i]); }
      }
   }
   // How many balls are in the air
   [[nodiscard]] std::size_t in_use() const;

private:
   friend struct Probe;                         // the tests look inside
   std::array<std::optional<Ball>, MAX_BALLS> slots_{};
};
