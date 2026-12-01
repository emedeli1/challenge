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
   // ❂❂ Your code ❂❂ (1)
   return {};
}

// Ya está escrito: la versión en la que se puede escribir usa la de solo lectura
Entity*
EntityManager::get(EntityRef r) {
   return const_cast<Entity*>(std::as_const(*this).get(r));
}

Entity const*
EntityManager::get(EntityRef r) const {
   // ❂❂ Your code ❂❂ (2)
   return nullptr;
}

void
EntityManager::destroy_entity(Entity& e) {
   // ❂❂ Your code ❂❂ (3)
}

std::size_t
Blackboard::forget_gone(EntityManager const& EM) {
   // ❂❂ Your code ❂❂ (4)
   return 0;
}
