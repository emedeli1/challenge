//========================================================================================
// Ejercicio 3: el nodo Selector
//
// TIENES QUE COMPLETAR ALGO: BehaviourTree::selector, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej03`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// El juego no usa este nodo.
//========================================================================================
#include <ai/bt.hpp>
#include <cmp/entity.hpp>

Status
BehaviourTree::selector(std::size_t i, Context& ctx) const {
   auto const&    kids{ nodes[i].children };
   std::uint32_t& at{ ctx.ai.memory.of[i] };          
   while (at < kids.size()) {                         // FIX E1: La forma anterior de iterar era erronea
      Status const s{ run(kids[at], ctx) };           // FIX E2: `kids[at]` es un node index; se debe llamar `run()` para conseguir su Status
      if (s == Status::Running) {
         return Status::Running;                      // FIX F1:Faltaba un return-
      }
      if (s == Status::Success) {
         at = 0;
         return Status::Success;
      }
      at += 1;                                        // FIX F2:, faltaba el at +=1 porque si paso a un while debo avanzar el at para evitar el bucle infinity
   }                                                  
   at = 0;
   return Status::Failure;
}