//========================================================================================
// Ejercicio 7: referencias que no caducan, y olvidar a quien ya no está, contando
//
// TIENES QUE COMPLETAR ALGO: EntityManager::ref, get, destroy_entity y
// Blackboard::forget_gone, en ❂❂ Your code ❂❂ (1), (2), (3) y (4).
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej07`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej07`.
//========================================================================================
#include <utility>
#include <ai/squad.hpp>
#include <man/man_entity.hpp>

EntityRef
EntityManager::ref(Entity const& e) const {
   std::size_t const i{ static_cast<std::size_t>(&e - entities_.data()) };
   return { .index = static_cast<std::uint8_t>(i), .gen = gens_[i] };
   return {};
}

// Ya está escrito: la versión en la que se puede escribir usa la de solo lectura
Entity*
EntityManager::get(EntityRef r) {
   return const_cast<Entity*>(std::as_const(*this).get(r));
}

Entity const*
EntityManager::get(EntityRef r) const {
   if (r.index >= entities_.size())
   {
      return nullptr;
   }
   Entity const& e{ entities_[r.index] };
   if(e.cmp.empty() || gens_[r.index] != r.gen)
   {
      return nullptr;
   }
   return &e;
}

void
EntityManager::destroy_entity(Entity& e) {
   std::size_t const i{ static_cast<std::size_t>(&e - entities_.data()) };
   e = Entity{};
   gens_[i] = static_cast<std::uint8_t>(gens_[i] + 1);
}

std::size_t
Blackboard::forget_gone(EntityManager const& EM) {
   std::size_t n{};
   for (Sighting& s : sightings)
   {
      if (s.used() && !EM.get(s.who))
      {
         s = Sighting{};
         n += 1;
      }
   }
   return n;
}
