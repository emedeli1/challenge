//========================================================================================
// Ejercicio 10: el entorno de una semilla: primero el sitio
//
// TIENES QUE COMPLETAR: las líneas que faltan en make_item_plan.
// Cada ❂❂ Your code ❂❂ es UNA línea, y su comentario dice lo que hace.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej10`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej10`.
//========================================================================================
#include <scn/item_plan.hpp>
#include <utils/rng.hpp>

std::array<ItemPlan, PLANNED_ITEMS>
make_item_plan(std::uint32_t seed) {
   constexpr auto SPOTS{ static_cast<std::uint32_t>(ITEM_SPOTS.size()) };
   // ❂❂ Your code ❂❂ (1): the generator: seed, or 1 if seed is 0
   Xorshift32 rng{ seed == 0 ? 1u : seed};
   std::array<ItemPlan, PLANNED_ITEMS> plan{};
   // ❂❂ Your code ❂❂ (2): the spot before: none yet, a value that is not a spot
   std::uint32_t before{ SPOTS }; //FIX e NULL -> SPOTS
   for (std::size_t k{}; k < plan.size(); k += 1) {
      // ❂❂ Your code ❂❂ (3): the spot: a number from 0 to SPOTS - 1
      std::uint32_t spot{ rng.below(SPOTS) };
      if (spot == before) { spot = (spot + 1) % SPOTS; }
      std::uint32_t const delay{ rng.below(150) };
      // ❂❂ Your code ❂❂ (4): the time of the object: the first one plus k times the gap
      auto const time{ ITEM_FIRST + k * ITEM_EVERY }; //FIX e no delay
      plan[k].tick = static_cast<std::uint32_t>(time) + delay;
      // ❂❂ Your code ❂❂ (5): the spot of the object
      plan[k].spot = static_cast<std::uint8_t>(spot); //FIX f faltaba
      before       = spot;
   }
   return plan;
}
