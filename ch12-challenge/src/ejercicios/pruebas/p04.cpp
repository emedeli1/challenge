// Pruebas del ejercicio 4: el nodo Utility con un mínimo (BehaviourTree::utility)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

using enum NodeKind;

// Three options. Curar: a sequence that succeeds and then goes on (it has a memory).
// Descansar: succeeds. Al centro: fails.
constexpr std::array<BtNodeDesc, 6> ROWS {{
     /* 0 */ rows::OK
   , /* 1 */ rows::RUN
   , /* 2 */ { .kind = Sequence, .name = "Plan", .children = { 0, 1 } }
   , /* 3 */ rows::OK
   , /* 4 */ rows::FAIL
   , /* 5 */ { .kind = Utility, .name = "Elige", .children = { 2, 3, 4 }
             , .scores = { S_HEAL, S_REST, S_CENTRE } }
}};

// A fighter who is hurt, near an item and tired: heal and rest are worth their weight,
// and centre is worth something if it has weight
Rig fighter(std::int32_t heal, std::int32_t rest, std::int32_t centre = 0) {
   Rig r{};
   r.ai.traits = weights(0, 0, centre, heal, rest);
   Percept& p{ r.ai.seen };
   p.item_here = true;
   p.item_dist = 40;
   p.damage    = 70;
   p.fatigue   = 80;
   return r;
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 4: el nodo Utility" };
   BehaviourTree const tree{ make_tree(ROWS) };

   t.p(1, "lo normal");
   {
      Rig r{ fighter(80, 50) };
      t.expect("Curar (80) gana a Descansar (50) y sigue en curso", r.think(tree)
             , Status::Running);
      t.expect("... apunta las puntuaciones de las tres opciones: 80, 50 y 0"
             , std::vector<int>{ r.score(2), r.score(3), r.score(4) }
             , std::vector<int>{ 80, 50, 0 });
      t.expect("... recuerda la opción que hace, más 1: la primera", r.mem(5)
             , std::uint32_t{ 1 });
      t.expect_true("... Descansar no se ejecuta", !r.ran(3));

      r.ai.traits = weights(0, 0, 0, 80, 85);
      t.expect("Descansar sube a 85, pero Curar vale 80 + 10 de la histéresis: sigue Curar"
             , r.think(tree), Status::Running);
      t.expect("... y no cambia de opción", r.mem(5), std::uint32_t{ 1 });

      r.ai.traits = weights(0, 0, 0, 80, 95);
      t.expect("Descansar sube a 95: gana, y acaba con éxito", r.think(tree)
             , Status::Success);
      t.expect("... la opción acabó: no recuerda ninguna", r.mem(5), std::uint32_t{ 0 });
      t.expect("... Curar, interrumpida, se olvida: su plan vuelve a 0", r.mem(2)
             , std::uint32_t{ 0 });
   }
   {
      Rig r{ fighter(80, 7) };
      t.expect("Descansar vale 7, menos de MIN_SCORE (8): no es una opción"
             , r.think(tree), Status::Running);
      t.expect("... se apunta como 0: las puntuaciones son 80, 0 y 0"
             , std::vector<int>{ r.score(2), r.score(3), r.score(4) }
             , std::vector<int>{ 80, 0, 0 });
   }

   t.p(2, "los límites");
   {
      Rig r{ fighter(0, 0) };
      t.expect("si todas las opciones valen 0, falla", r.think(tree), Status::Failure);
      t.expect("... no recuerda nada", r.mem(5), std::uint32_t{ 0 });
      t.expect_true("... y no ejecuta ninguna opción", !r.ran(2) && !r.ran(3) && !r.ran(4));
   }
   {
      Rig r{ fighter(7, 5) };
      t.expect("si todas valen menos de MIN_SCORE, ninguna cuenta: falla"
             , r.think(tree), Status::Failure);
      t.expect_true("... y no ejecuta ninguna opción", !r.ran(2) && !r.ran(3) && !r.ran(4));
      t.expect("... se apuntan como 0, no con lo que valían"
             , std::vector<int>{ r.score(2), r.score(3), r.score(4) }
             , std::vector<int>{ 0, 0, 0 });
   }
   {
      Rig r{ fighter(8, 0) };
      t.expect("una opción que vale justo MIN_SCORE (8) sí cuenta"
             , r.think(tree), Status::Running);
      t.expect("... y se apunta con su valor", r.score(2), 8);
   }
   {
      Rig r{ fighter(0, 0, 300) };
      t.expect("si la opción elegida falla, la Utility falla (no prueba otra)"
             , r.think(tree), Status::Failure);
      t.expect_true("... ejecutó la opción que falla", r.ran(4));
      t.expect("... no recuerda nada", r.mem(5), std::uint32_t{ 0 });
   }
   {
      Rig r{ fighter(80, 0) };
      (void)r.think(tree);
      r.ai.traits = weights(0, 0, 0, 7, 0);
      t.expect("la opción que hacía baja a 7, menos de MIN_SCORE, y no hay otra: falla"
             , r.think(tree), Status::Failure);
      t.expect("... la opción que hacía se olvida", r.mem(2), std::uint32_t{ 0 });
      t.expect("... y la Utility ya no recuerda ninguna", r.mem(5), std::uint32_t{ 0 });
   }
}
