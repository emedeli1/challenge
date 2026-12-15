#pragma once
// The orbs, in a POOL. An orb lives a second or so: it is shot, it flies and it hits
// someone or fades. They are many, and short-lived: they are not entities, and they
// never ask the heap for memory.
//
// The pool is an array of MAX_ORBS slots that exists all along the match. A slot holds
// an orb or nothing (std::optional<Orb>). The memory of a slot is always there; the
// ORB OBJECT is not:
//   alloc     the lifetime of a new orb begins in the first free slot
//   release   the lifetime of that orb ends, and the slot is free for another
// Like the slots of the EntityManager: the memory stays, and the objects in it change.
#include <array>
#include <cstdint>
#include <optional>
#include <scn/rules.hpp>
#include <utils/box.hpp>
#include <utils/vec2.hpp>

struct Orb {
   Vec2         pos{};
   Vec2         vel{};          // pixels per tick
   std::uint8_t side{};         // who shot it: it only hurts the other side
   std::int32_t ticks{};        // ticks until it fades
};

inline constexpr std::size_t MAX_ORBS{ 8 };

// The box of an orb: where it touches platforms and fighters
[[nodiscard]] inline Box orb_box(Orb const& o) {
   return { o.pos - Vec2{ ORB_RADIUS, ORB_RADIUS }, o.pos + Vec2{ ORB_RADIUS, ORB_RADIUS } };
}

struct OrbPool {
   // A new orb, a copy of o, in the first free slot: a pointer to it. No free slot:
   // nullptr, and the shot is lost (scn/orbs_alloc.cpp)
   [[nodiscard]] Orb* alloc(Orb const& o);
   // The orb at slot i ends: its slot is free (scn/orbs_alloc.cpp)
   void release(std::size_t i);

   // Every orb in the air, with the number of its slot. An orb may be released while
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
   // How many orbs are in the air (scn/orbs_in_use.cpp)
   [[nodiscard]] std::size_t in_use() const;

private:
   std::array<std::optional<Orb>, MAX_ORBS> slots_{};
};
