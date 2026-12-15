//========================================================================================
// Ejercicio 4: el nodo Utility, con un mínimo
//
// TIENES QUE COMPLETAR: las líneas que faltan en BehaviourTree::utility.
// Cada ❂❂ Your code ❂❂ es UNA línea, y su comentario dice lo que hace.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej04`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej04`.
//========================================================================================
#include <ai/bt.hpp>
#include <ai/utility.hpp>
#include <cmp/entity.hpp>

Status
BehaviourTree::utility(std::size_t i, Context& ctx) const {
   BtNode const&  n{ nodes[i] };
   std::uint32_t& doing{ ctx.ai.memory.of[i] };     // the option it does, + 1
   std::array<std::int32_t, MAX_CHILDREN> scores{};
   for (std::size_t k{}; k < n.children.size(); k += 1) {
      scores[k] = score_of(SCORES[n.scores[k]], ctx.ai.seen, ctx.ai.traits);
      if (scores[k] < MIN_SCORE) { scores[k] = 0; }
      ctx.ai.last.score[n.children[k]] = scores[k];
   }
   std::size_t const was{ doing == 0 ? NONE : static_cast<std::size_t>(doing - 1) };
   std::size_t const best{ choose({ scores.data(), n.children.size() }, was) };
   if (was != NONE && was != best) {
      reset(n.children[was], ctx.ai.memory);
   }
   if (best == NONE) {
      doing = 0;
      return Status::Failure;
   }
   Status const s{ run(n.children[best], ctx) };
   doing = s == Status::Running ? static_cast<std::uint32_t>(best + 1) : 0;
   return s;
}
//las lineas 2,3,4,5 son un fix de E