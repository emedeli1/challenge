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
      bool hit = false; //FIX E1 falta hit por que se planteo que la bola debia desaparecer siempre
      EM_.for_each_matching(CMP_PLAYER, [&](Entity& e) { //FIX E2 declaracion mal hecha del for each; FIX S EM -> EM_
         Box const collision{ ball_box(b) }; //FIX E3 el planteamiento del ejercicio era erroneo, habia que crear un box de colision nuevo, no modificar ballbox, que no es un objeto, si no una funcion
         if (collision.overlaps(e.col.box_at(e.phy.pos))) { //Esto es una continuacion de lo anterior
            if (e.player.team != b.team) {
               paint(e);
               hit = true;// FIX E1
            }
         }
      });

      if(hit) { //FIX E1
         balls_.release(i); //FIX N: release es una funcion de balls_
      }
   });
}