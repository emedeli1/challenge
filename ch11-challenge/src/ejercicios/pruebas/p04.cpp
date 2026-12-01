// Pruebas del ejercicio 4: corrige el nodo HASTA (until_)
#include <ejercicios/pruebas/prueba.hpp>

using namespace rows;
using enum NodeKind;

namespace {

// HASTA is not a kind of node: the tests call it on a MIENTRAS row (a question and a
// child) and make the player think as SceneGame::think does it
Status until_(Rig& r, BehaviourTree const& tree, std::size_t i, Percept const& p) {
   r.ai.seen  = p;
   r.ai.order = { .doing = "", .to = p.me, .speed = 0.0f };
   r.ai.last  = {};
   Context ctx{ .ai = r.ai, .squad = r.squad, .now = r.now };
   r.now += 1;
   return tree.until_(i, ctx);
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 4: el nodo HASTA" };

   // 0 SEE (the question), 1 OK, 2 RUN, 3 Sequence(OK, RUN) (the child), 4 HASTA
   std::array<BtNodeDesc, 5> const rows {{ SEE, OK, RUN
      , { .kind = Sequence, .children = { 1, 2 } }
      , { .kind = While, .children = { 0, 3 } } }};
   BehaviourTree const tree{ make_tree(rows) };

   t.p(1, "lo normal");
   Rig r;
   t.expect("con un no, ejecuta el hijo y responde lo que él: en curso"
          , until_(r, tree, 4, percept(false)), Status::Running);
   t.expect("... el hijo se ha ejecutado", r.ran(3), true);
   t.expect("con un sí, ya no hace falta el hijo: éxito"
          , until_(r, tree, 4, percept(true)), Status::Success);
   t.expect("... y el hijo no se ejecuta", r.ran(3), false);
   {
      std::array<BtNodeDesc, 3> const w {{ SEE, OK, { .kind = While
         , .children = { 0, 1 } } }};
      Rig a;
      t.expect("si el hijo acaba con éxito, HASTA también"
             , until_(a, make_tree(w), 2, percept(false)), Status::Success);
      std::array<BtNodeDesc, 3> const w2 {{ SEE, { .kind = Check, .what = SQUAD_KNOWS }
         , { .kind = While, .children = { 0, 1 } } }};
      Rig b;
      t.expect("si el hijo falla, HASTA también"
             , until_(b, make_tree(w2), 2, percept(false, false)), Status::Failure);
   }

   t.p(2, "los límites");
   Rig q;
   (void)until_(q, tree, 4, percept(false));
   t.expect("a medias, el hijo recuerda por dónde va", q.mem(3), std::uint32_t{ 1 });
   t.expect("la pregunta se repite cada vez: ahora un sí, y acaba"
          , until_(q, tree, 4, percept(true)), Status::Success);
   t.expect("el jugador olvida al hijo", q.mem(3), std::uint32_t{ 0 });
   t.expect("cuando vuelve el no, el hijo empieza de cero (se ejecuta su acción de arranque)"
          , (until_(q, tree, 4, percept(false)), q.ran(1)), true);
   t.expect("... y HASTA sigue en curso", until_(q, tree, 4, percept(false))
          , Status::Running);
}
