//========================================================================================
// Ejercicio 9: el pool de bolas, que da siempre el último hueco libre
//
// TIENES QUE COMPLETAR ALGO: BallPool::alloc e in_use, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej09`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej09`.
//========================================================================================
#include <scn/balls.hpp>

Ball*
BallPool::alloc(Ball const& b) {
   // ❂❂ Your code ❂❂ (1)
   return nullptr;
}

void
BallPool::release(std::size_t i) {
   slots_[i].reset();
}

std::size_t
BallPool::in_use() const {
   // ❂❂ Your code ❂❂ (2)
   return 0;
}
