// Pruebas del ejercicio 2: ejecutar un nodo con un switch, con preguntas negadas (run)
#include <ejercicios/pruebas/prueba.hpp>

using namespace rows;
using enum NodeKind;

namespace {
constexpr BtNodeDesc NOT_SEE{ .kind = Check, .what = SEES_RIVAL, .n = 1 };
constexpr BtNodeDesc NOT_KNOW{ .kind = Check, .what = SQUAD_KNOWS, .n = 1 };
}

int main() {
   Prueba t{ "Ejercicio 2: ejecutar un nodo con un switch" };

   t.p(1, "lo normal");
   {
      std::array<BtNodeDesc, 1> const q {{ SEE }};
      BehaviourTree const tree{ make_tree(q) };
      Rig a;
      t.expect("una pregunta con un sí: éxito", a.think(tree, percept(true))
             , Status::Success);
      Rig b;
      t.expect("una pregunta con un no: fallo", b.think(tree, percept(false))
             , Status::Failure);
      t.expect("... y la respuesta queda apuntada para el panel"
             , b.ran(0) && b.status(0) == Status::Failure, true);
   }
   {
      std::array<BtNodeDesc, 1> const q {{ NOT_SEE }};
      BehaviourTree const tree{ make_tree(q) };
      Rig a;
      t.expect("una pregunta negada con un sí: fallo (lo nuevo)"
             , a.think(tree, percept(true)), Status::Failure);
      Rig b;
      t.expect("una pregunta negada con un no: éxito", b.think(tree, percept(false))
             , Status::Success);
      t.expect("... y se apunta lo que responde el nodo, ya negado"
             , b.ran(0) && b.status(0) == Status::Success, true);
      std::array<BtNodeDesc, 1> const k {{ NOT_KNOW }};
      Rig c;
      t.expect("cada pregunta mira lo suyo: «¿No sabe la escuadra?» no mira lo que ve"
             , c.think(make_tree(k), percept(true, false)), Status::Success);
   }
   {
      std::array<BtNodeDesc, 1> const a1 {{ OK }};
      std::array<BtNodeDesc, 1> const a2 {{ RUN }};
      Rig a;
      t.expect("una acción que acaba: éxito"
             , a.think(make_tree(a1), percept()), Status::Success);
      t.expect("... y escribe qué hace", a.doing(), doing_of(STOP));
      Rig b;
      t.expect("una acción que dura: en curso", b.think(make_tree(a2), percept())
             , Status::Running);
      t.expect("... y escribe qué hace", b.doing(), doing_of(GUARD_ZONE));
   }

   t.p(2, "los límites");
   {
      // Each kind of node reaches its own function: only that one leaves this
      std::array<BtNodeDesc, 3> const seq {{ OK, RUN, { .kind = Sequence
         , .children = { 0, 1 } } }};
      std::array<BtNodeDesc, 3> const sel {{ SEE, RUN, { .kind = Selector
         , .children = { 0, 1 } } }};
      std::array<BtNodeDesc, 3> const pri {{ SEE, RUN, { .kind = Priority
         , .children = { 0, 1 } } }};
      Rig a, b, c;
      BehaviourTree const s1{ make_tree(seq) };
      BehaviourTree const s2{ make_tree(sel) };
      BehaviourTree const s3{ make_tree(pri) };
      t.expect("Secuencia: recuerda el hijo por el que va (el 2.º: 1)"
             , (a.think(s1, percept()), a.mem(2)), std::uint32_t{ 1 });
      t.expect("Selector: recuerda el hijo por el que va (el 2.º: 1)"
             , (b.think(s2, percept()), b.mem(2)), std::uint32_t{ 1 });
      t.expect("Prioridad: recuerda el hijo que corría, más 1 (el 2.º: 2)"
             , (c.think(s3, percept()), c.mem(2)), std::uint32_t{ 2 });
      std::array<BtNodeDesc, 4> const par {{ RUN, OK, RUN, { .kind = Parallel
         , .children = { 0, 1, 2 } } }};
      Rig d;
      t.expect("Paralelo: ejecuta todos sus hijos", (d.think(make_tree(par), percept())
             , d.ran(0) && d.ran(1) && d.ran(2)), true);
      std::array<BtNodeDesc, 2> const inv {{ SEE, { .kind = Inverter, .children = { 0 } } }};
      Rig e;
      t.expect("NO: el sí es no", e.think(make_tree(inv), percept(true))
             , Status::Failure);
      std::array<BtNodeDesc, 3> const whl {{ SEE, RUN, { .kind = While
         , .children = { 0, 1 } } }};
      Rig f, g;
      t.expect("MIENTRAS: con un sí, ejecuta el hijo"
             , f.think(make_tree(whl), percept(true)), Status::Running);
      t.expect("MIENTRAS: con un no, falla", g.think(make_tree(whl), percept(false))
             , Status::Failure);
      std::array<BtNodeDesc, 2> const rep {{ OK, { .kind = Repeat, .n = 2
         , .children = { 0 } } }};
      Rig h;
      t.expect("Repetir: 2 veces; la primera, en curso"
             , h.think(make_tree(rep), percept()), Status::Running);
   }
   {
      // A negated question inside a sequence: 0 NOT SEE, 1 OK, 2 Sequence
      std::array<BtNodeDesc, 3> const seq {{ NOT_SEE, OK, { .kind = Sequence
         , .children = { 0, 1 } } }};
      BehaviourTree const tree{ make_tree(seq) };
      Rig a;
      t.expect("«si no ve a nadie, para»: sin rival, la secuencia sigue y acaba"
             , a.think(tree, percept(false)), Status::Success);
      t.expect("... y la acción escribe qué hace", a.doing(), doing_of(STOP));
      Rig b;
      t.expect("con un rival a la vista, la secuencia falla en la pregunta negada"
             , b.think(tree, percept(true)), Status::Failure);
      t.expect("... y la acción no se ejecuta", b.ran(1), false);
      t.expect("la raíz apunta lo que responde", b.status(2), Status::Failure);
   }
}
