// Pruebas del ejercicio 3: el nodo Selector
#include <ejercicios/pruebas/prueba.hpp>

using namespace rows;
using enum NodeKind;

int main() {
   Prueba t{ "Ejercicio 3: el nodo Selector" };

   t.p(1, "lo normal");
   {
      std::array<BtNodeDesc, 3> const rows {{ SEE, OK, { .kind = Selector
         , .children = { 0, 1 } } }};
      BehaviourTree const tree{ make_tree(rows) };
      Rig a;
      t.expect("el primero falla y el segundo acaba: éxito"
             , a.think(tree, percept(false)), Status::Success);
      t.expect("empieza de nuevo: no recuerda nada", a.mem(2), std::uint32_t{ 0 });
      Rig b;
      t.expect("el primero acaba: éxito, sin probar el segundo"
             , b.think(tree, percept(true)), Status::Success);
      t.expect("... el segundo no se ejecuta", b.ran(1), false);
   }
   {
      std::array<BtNodeDesc, 3> const rows {{ SEE, KNOW, { .kind = Selector
         , .children = { 0, 1 } } }};
      Rig a;
      t.expect("todos fallan: fallo", a.think(make_tree(rows), percept(false, false))
             , Status::Failure);
      t.expect("... y empieza de nuevo la próxima vez: no recuerda nada", a.mem(2)
             , std::uint32_t{ 0 });
   }

   t.p(2, "los límites");
   {
      // 0 SEE, 1 OK, 2 RUN, 3 Sequence, 4 Selector(SEE, Sequence)
      std::array<BtNodeDesc, 5> const rows {{ SEE, OK, RUN
         , { .kind = Sequence, .children = { 1, 2 } }
         , { .kind = Selector, .children = { 0, 3 } } }};
      BehaviourTree const tree{ make_tree(rows) };
      Rig a;
      t.expect("el primero falla y el segundo sigue en curso"
             , a.think(tree, percept(false)), Status::Running);
      t.expect("recuerda el hijo por el que va: el segundo (1)", a.mem(4)
             , std::uint32_t{ 1 });
      t.expect("aunque ahora el primero pudiera, sigue por donde iba"
             , a.think(tree, percept(true)), Status::Running);
      t.expect("... sin volver a preguntar al primero", a.ran(0), false);
   }
   {
      // The last child fails after the first ones failed: 0 SEE, 1 KNOW, 2 RUN
      std::array<BtNodeDesc, 4> const rows {{ SEE, KNOW, RUN, { .kind = Selector
         , .children = { 0, 1, 2 } } }};
      BehaviourTree const tree{ make_tree(rows) };
      Rig a;
      t.expect("falla el primero, falla el segundo, sigue el tercero: en curso"
             , a.think(tree, percept(false, false)), Status::Running);
      t.expect("recuerda el tercero (2)", a.mem(3), std::uint32_t{ 2 });
   }
   {
      // After an end, it starts again from the first child
      std::array<BtNodeDesc, 3> const rows {{ SEE, OK, { .kind = Selector
         , .children = { 0, 1 } } }};
      BehaviourTree const tree{ make_tree(rows) };
      Rig a;
      (void)a.think(tree, percept(false));
      t.expect("la vez siguiente vuelve a preguntar al primero: ahora un sí"
             , (a.think(tree, percept(true)), a.ran(1)), false);
   }
}
