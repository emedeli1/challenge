//========================================================================================
// Ejercicio 9: variar un perfil: otro orden y otros porcentajes
//
// TIENES QUE ESCRIBIR: vary, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej09`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej09`.
//========================================================================================
#include <algorithm>
#include <ai/profile.hpp>
#include <utils/rng.hpp>

Profile
vary(Profile const& base, std::uint32_t seed, std::int32_t id) {
   Xorshift32 rng{ seed * 2654435761u + static_cast<std::uint32_t>(id) * 40503u + 1u };
   for (int warm{}; warm < 4; warm += 1) { (void)rng.next(); }     // mix the start

   Profile p{ base };
   p.walk = base.walk * (90.0f + (float)rng.below(21) )/ 100.0f; //FIX s faltaba paréntesis
   auto w {base.weight};
   for (std::int32_t& w : p.weight) {
      w = w * static_cast<std::int32_t>(80 + rng.below(41)) / 100; //FIX e era un array
   }
   p.react = base.react - 1 + rng.below(3); //FIX s + -> -
   if (p.react < 1) p.react = 1; //FIX f falta comprobación
   return p;
}
