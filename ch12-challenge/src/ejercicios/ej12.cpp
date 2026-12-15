//========================================================================================
// Ejercicio 12: un luchador de otro nivel, con topes
//
// TIENES QUE ESCRIBIR: apply_level, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej12`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej12`.
//========================================================================================
#include <algorithm>
#include <ai/humanity.hpp>
#include <scn/rules.hpp>

Profile
apply_level(Profile const& base, std::int32_t level) {
   Profile p{ base };
   auto const k { std::clamp(level, MIN_LEVEL, MAX_LEVEL) - 1};
   LevelMod const& m {LEVELS[static_cast<std::size_t>(k)]};
   p.think_every     = std::min(p.think_every + m.think_add, MAX_THINK);
   p.react           = std::min(p.react + m.react_add, MAX_REACT);
   p.walk            = base.walk * static_cast<float>(m.walk_pct) / 100.0f;
   return p;
}
