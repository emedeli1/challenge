//========================================================================================
// Ejercicio 2: a la inversa: multiplicar
//
// TIENES QUE REESCRIBIR: score_product, el código de la función, como pide el enunciado.
//
// 1. Pasa aquí tu código del papel, tal cual, y borra la marca ❂❂ Rewrite ❂❂.
// 2. Ejecuta `make ej02`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// El juego no usa este ejercicio: solo sus pruebas.
//========================================================================================
#include <algorithm>
#include <ai/utility.hpp>

namespace mine {

std::int32_t
score_product(ScoreDef const& def, Percept const& p, Profile const& prof) {
   // ❂❂ Rewrite ❂❂ the code of this function
   std::int32_t lowest{ 100 };
   for (Consideration const& c : def.considerations) {
      lowest = std::min(lowest, curve_value(c.curve, input_value(c.input, p)));
   }
   return prof.weight[static_cast<std::size_t>(def.opt)] * lowest / 100;
}

} // namespace mine
