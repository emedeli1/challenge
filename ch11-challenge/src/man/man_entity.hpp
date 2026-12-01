#pragma once
// The entity manager: it owns the entities and lends them to the systems. Every slot
// exists from the start: an Entity object lives as long as the manager. A slot is in
// use from new_entity to destroy_entity, and then it is free for another entity.
// The same ideas as man_entity of the Game Boy: new_entity = man_entity_alloc,
// destroy_entity = man_entity_free, for_each_matching = man_entity_for_each_matching.
//
// New: the GENERATION of each slot, the times it has been freed. With it, an
// EntityRef knows if its entity still exists (man/entity_ref.hpp)
#include <cstddef>
#include <cstdint>
#include <vector>
#include <cmp/entity.hpp>
#include <man/entity_ref.hpp>

inline constexpr std::size_t MAX_ENTITIES{ 64 };

struct EntityManager {
   // All the slots, free, generation 0. The vectors never grow (man/man_entity.cpp)
   [[nodiscard]] explicit EntityManager(std::size_t max_entities);

   // A free slot with these components. There is always one: MAX_ENTITIES is enough
   // for the game (static_assert in scene_game.cpp). If not, the program stops
   // (man/man_entity_alloc.cpp)
   [[nodiscard]] Entity& new_entity(CmpMask cmp);
   // Its slot is free again, one generation more: the next new_entity can reuse it
   // for something else (man/man_entity_alloc.cpp)
   void destroy_entity(Entity& e);

   // A reference to an entity in use, and back: the entity, or nullptr if it no longer
   // exists (its slot is free, or it has another generation) (man/man_entity_ref.cpp)
   [[nodiscard]] EntityRef     ref(Entity const& e) const;
   [[nodiscard]] Entity*       get(EntityRef r);
   [[nodiscard]] Entity const* get(EntityRef r) const;

   // Every entity in use, always in the same order. It walks with an index (not with
   // iterators) because a system may create entities while it walks
   void for_each(auto&& process) {
      for (std::size_t i{}; i < entities_.size(); i += 1) {
         if (!entities_[i].cmp.empty()) { process(entities_[i]); }
      }
   }
   void for_each(auto&& process) const {
      for (std::size_t i{}; i < entities_.size(); i += 1) {
         if (!entities_[i].cmp.empty()) { process(entities_[i]); }
      }
   }
   // Only the entities that have ALL the components of mask
   void for_each_matching(CmpMask mask, auto&& process) {
      for_each([&](Entity& e) {
         if (e.cmp.has(mask)) { process(e); }
      });
   }
   void for_each_matching(CmpMask mask, auto&& process) const {
      for_each([&](Entity const& e) {
         if (e.cmp.has(mask)) { process(e); }
      });
   }
   // The first entity in use with ALL the components of mask, or nullptr
   // (man/man_entity_first_matching.cpp)
   [[nodiscard]] Entity*       first_matching(CmpMask mask);
   [[nodiscard]] Entity const* first_matching(CmpMask mask) const;

   [[nodiscard]] std::vector<Entity> const& entities() const { return entities_; }
   [[nodiscard]] std::uint8_t generation(std::size_t i) const { return gens_[i]; }

private:
   std::vector<Entity>       entities_{};
   std::vector<std::uint8_t> gens_{};      // gens_[i]: the generation of slot i
};
