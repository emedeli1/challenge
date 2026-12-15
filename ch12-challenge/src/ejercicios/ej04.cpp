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
      // ❂❂ Your code ❂❂ (1): under MIN_SCORE this option is not one: it is worth 0
      ctx.ai.last.score[n.children[k]] = scores[k];
   }
   // ❂❂ Your code ❂❂ (2): the option it was doing: none if doing is 0, else doing - 1
   std::size_t const was{ NONE };
   std::size_t const best{ choose({ scores.data(), n.children.size() }, was) };
   if (was != NONE && was != best) {
      // ❂❂ Your code ❂❂ (3): it changes its mind: forget the old option (reset)
   }
   if (best == NONE) {
      // ❂❂ Your code ❂❂ (4): no option: it does not remember any
      return Status::Failure;
   }
   // ❂❂ Your code ❂❂ (5): run the best option, the child of the row n.children at best
   Status const s{ Status::Failure };
   doing = s == Status::Running ? static_cast<std::uint32_t>(best + 1) : 0;
   return s;
}
