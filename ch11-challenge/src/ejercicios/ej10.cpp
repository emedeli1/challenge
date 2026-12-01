//========================================================================================
// Ejercicio 10: las bolas pintan a todos los rivales que tocan
//
// TIENES QUE COMPLETAR ALGO: SceneGame::balls_hit, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej10`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej10`.
//========================================================================================
#include <scn/scene_game.hpp>

void
SceneGame::balls_hit() {
   balls_.for_each([&](std::size_t i, Ball& b) {
      // ❂❂ Your code ❂❂
   });
}
