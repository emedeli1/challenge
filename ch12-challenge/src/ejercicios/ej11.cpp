//========================================================================================
// Ejercicio 11: cuánto cansa lo que hace un luchador
//
// TIENES QUE CONSTRUIR: fatigue_after, con las líneas del enunciado, como en tu papel.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej11`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej11`.
//========================================================================================
#include <algorithm>
#include <ai/humanity.hpp>

std::int32_t
fatigue_after(std::int32_t fatigue, Effort effort) {
   std::int32_t change{};
   switch (effort)
   {
      case Effort::Rest:   change = -40; break;
      case Effort::Idle:   change = -2; break;
      case Effort::Walk:   change = 5; break;
      case Effort::Jump:   change = 50; break;
      case Effort::Shot:   change = 100; break;
      case Effort::Strike:   change = 200; break;
   }
   return std::clamp(fatigue + change, 0, FATIGUE_MAX);
}
