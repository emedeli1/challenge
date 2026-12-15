// Pruebas del ejercicio 10: el entorno de una semilla, primero el sitio (make_item_plan)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

// The plan as numbers: tick and spot of each item
std::vector<int> flat(std::array<ItemPlan, PLANNED_ITEMS> const& plan) {
   std::vector<int> out;
   for (ItemPlan const& p : plan) {
      out.push_back(static_cast<int>(p.tick));
      out.push_back(static_cast<int>(p.spot));
   }
   return out;
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 10: el entorno de una semilla" };

   t.p(1, "lo normal");
   {
      t.expect("el plan de la semilla 2026: cuándo sale cada objeto y dónde"
             , flat(make_item_plan(2026))
             , std::vector<int>{ 805, 2, 1919, 0, 2950, 1, 4086, 3, 5202, 4, 6326, 1 });
      t.expect("el de la semilla 1", flat(make_item_plan(1))
             , std::vector<int>{ 839, 4, 1895, 1, 2904, 3, 4060, 2, 5182, 4, 6343, 0 });
      t.expect("el de la semilla 99", flat(make_item_plan(99))
             , std::vector<int>{ 789, 4, 1916, 2, 2994, 1, 4066, 2, 5100, 0, 6253, 1 });
      t.expect("el de la semilla 2: dos veces el sorteo repite el sitio y pasa al siguiente"
             , flat(make_item_plan(2))
             , std::vector<int>{ 820, 3, 1822, 4, 2931, 0, 4040, 1, 5205, 4, 6235, 3 });
      t.expect("la misma semilla, el mismo plan", flat(make_item_plan(2026))
             , flat(make_item_plan(2026)));
   }

   t.p(2, "los límites");
   {
      t.expect("el primer objeto puede salir en el sitio 0: antes no hay ningún sitio"
             , flat(make_item_plan(5))
             , std::vector<int>{ 779, 0, 1935, 2, 3009, 1, 4149, 3, 5177, 1, 6275, 3 });
      t.expect("la semilla 0 no sirve al generador: se trata como la 1"
             , flat(make_item_plan(0)), flat(make_item_plan(1)));
      for (std::uint32_t seed : { 5u, 123u, 4000000000u }) {
         auto const plan{ make_item_plan(seed) };
         bool windows{ true };
         bool different{ true };
         bool spots{ true };
         for (std::size_t k{}; k < plan.size(); k += 1) {
            auto const from{ static_cast<std::uint32_t>(ITEM_FIRST)
                           + static_cast<std::uint32_t>(k) * static_cast<std::uint32_t>(ITEM_EVERY) };
            windows = windows && plan[k].tick >= from && plan[k].tick < from + 150;
            spots   = spots && plan[k].spot < ITEM_SPOTS.size();
            if (k > 0) { different = different && plan[k].spot != plan[k - 1].spot; }
         }
         std::string const s{ std::to_string(seed) };
         t.expect_true("semilla " + s + ": el objeto k sale entre su hora y 149 ticks después"
                     , windows);
         t.expect_true("semilla " + s + ": un sitio nunca es el del objeto anterior", different);
         t.expect_true("semilla " + s + ": los sitios existen", spots);
      }
   }
}
