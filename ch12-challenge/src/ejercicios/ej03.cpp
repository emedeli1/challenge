//========================================================================================
// Ejercicio 3: elegir: si empatan, la última
//
// TIENES QUE ESCRIBIR: choose, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej03`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej03`.
//========================================================================================
#include <ai/utility.hpp>

std::size_t
choose(std::span<std::int32_t const> scores, std::size_t doing) {
   std::size_t  best{ NONE };
   std::int32_t best_score{ 0 };
   for (std::size_t i{}; i < scores.size(); i += 1) {
      // ❂❂ Your code ❂❂
   }
   return best;
}
