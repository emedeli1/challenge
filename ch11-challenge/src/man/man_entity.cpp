#include "man_entity.hpp"

//-----------------------------------------------------------------------------
// All the slots at once, free (an Entity{} has cmp empty), generation 0. The vectors
// never grow: the systems create entities while they walk them, and if they grew
// their buffers would move and every Entity& would be left dangling.
//-----------------------------------------------------------------------------
EntityManager::EntityManager(std::size_t max_entities) {
   entities_.resize(max_entities);
   gens_.resize(max_entities);
}
