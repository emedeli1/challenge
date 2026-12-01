//========================================================================================
// Ejercicio 2: ejecutar un nodo con un `switch`, con preguntas que se pueden negar
//
// TIENES QUE COMPLETAR ALGO: BehaviourTree::run(i, ctx), en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej02`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej02`.
//========================================================================================
#include <ai/bt.hpp>
#include <ai/players.hpp>
#include <cmp/entity.hpp>

Status
BehaviourTree::run(std::size_t i, Context& ctx) const {
   BtNode const& n{ nodes[i] };
   Status s{ Status::Failure };
   switch (n.kind) {
   case NodeKind::Sequence:  s = sequence(i, ctx);   break;
   case NodeKind::Selector:  s = selector(i, ctx);   break;
   case NodeKind::Priority:  s = priority(i, ctx);   break;
   case NodeKind::Parallel:  s = parallel(i, ctx);   break;
   case NodeKind::While:     s = while_(i, ctx);     break;
   case NodeKind::Inverter:  s = inverter(i, ctx);   break;
   case NodeKind::Repeat:    s = repeat(i, ctx);     break;
   // ❂❂ Your code ❂❂
case NodeKind::Check: {
      bool ok{ QUESTIONS[n.what].holds(ctx.ai.seen) };
      if (n.n == 1) { ok = !ok; }
      s = ok ? Status::Success : Status::Failure;
      break;
   }
   case NodeKind::Act:
      ctx.ai.order.doing = n.text;
      s = ACTIONS[n.what].run(ctx);
      break;
   }
   ctx.ai.last.status[i] = s;
   ctx.ai.last.ran[i]    = true;
   return s;
}