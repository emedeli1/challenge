#pragma once
// A way to remember an entity that does not dangle: the number of its slot, and the
// generation of that slot when it was taken.
//
// A pointer (Entity*) to an entity says WHERE it is, not WHICH one it is. When the
// entity is destroyed, its slot is free, and the next new_entity reuses it for
// another entity: the old pointer still points there, and now it reads another one.
// The manager counts how many times each slot has been freed (its generation). A
// reference whose generation is not the one of its slot now is of an entity that no
// longer exists: EntityManager::get gives nullptr (man/man_entity_ref.cpp).
#include <cstdint>

struct EntityRef {
   std::uint8_t index{ NOBODY };    // its slot in the manager
   std::uint8_t gen{};              // the generation of that slot when it was taken

   static constexpr std::uint8_t NOBODY{ 255 };   // a reference to nobody

   [[nodiscard]] constexpr bool operator==(EntityRef const&) const = default;
};
