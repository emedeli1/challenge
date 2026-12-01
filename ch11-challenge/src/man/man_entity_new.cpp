// Taking a slot. Like man_entity_alloc of the Game Boy: the memory is always there, and
// every slot is used again and again.
//   new_entity   the first free slot (cmp empty), clean, with those components.
//                If there is none, it is a bug: the program cannot go on
#include "man_entity.hpp"
#include <exception>
#include <print>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Entity&
EntityManager::new_entity(CmpMask cmp) {
   for (Entity& slot : entities_) {
      if (slot.cmp.empty()) {
         slot     = Entity{};
         slot.cmp = cmp;
         return slot;
      }
   }
   std::println(stderr, "new_entity: no free slot (MAX_ENTITIES is too small)");
   std::terminate();
}
