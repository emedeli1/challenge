//========================================================================================
// Ejercicio 4: corrige el nodo HASTA
//
// TIENES QUE CORREGIR ALGO: BehaviourTree::until_, en ❂❂ Corrige aquí ❂❂.
//
// 1. Corrige aquí el código, que compila y a primera vista parece bien.
// 2. Ejecuta `make ej04`: las pruebas P1 y P2.
// 3. Explica cada cambio con su comentario: `// FIX <tipo><nº>: <motivo>`.
// El juego no usa este nodo.
//========================================================================================
#include <ai/bt.hpp>
#include <cmp/entity.hpp>

Status
BehaviourTree::until_(std::size_t i, Context& ctx) const {
   auto const& kids{ nodes[i].children };
   if (run(kids[0], ctx) == Status::Success) {
      // ❂❂ Corrige aquí ❂❂ (1)
      return Status::Failure;
   }
   // ❂❂ Corrige aquí ❂❂ (2)
   (void)run(kids[1], ctx);
   return Status::Running;
}
