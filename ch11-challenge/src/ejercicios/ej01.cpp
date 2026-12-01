//========================================================================================
// Ejercicio 1: de la tabla al árbol, con una comprobación más
//
// TIENES QUE COMPLETAR ALGO: build_bt, en ❂❂ Your code ❂❂ (1) y (2).
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej01`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej01`. Si tu tabla de un equipo tiene un fallo,
//    el juego no arranca y te dice qué fila falla.
//========================================================================================
#include <ai/bt.hpp>
#include <ai/players.hpp>

using enum NodeKind;
using enum BuildProblem;

namespace {

std::unexpected<BuildError> fail(BuildProblem p, std::size_t row) {
   return std::unexpected{ BuildError{ .problem = p, .row = row } };
}

} // namespace

std::expected<BehaviourTree, BuildError>
build_bt(std::span<BtNodeDesc const> table) {
   if (table.empty())            { return fail(Empty, 0); }
   if (table.size() > MAX_NODES) { return fail(TooManyNodes, MAX_NODES); }
   // ❂❂ Your code ❂❂ (1)
   BehaviourTree tree {};
   for(std::size_t i{}; i < table.size(); i += 1) {
      BtNodeDesc const& row = table[i];
      BtNode node{ .kind = row.kind, .text = row.name, .what = row.what
                 , .n = row.n, .children = row.children };
         for (std::uint8_t child : row.children) {             // FIX F1: Me faltaba los corchete de esta afunción. 
            if (child >= i) { return fail(ChildNotBuilt, i); }
         }
         std::size_t const has{ row.children.size() };
         if (has > MAX_CHILDREN) { return fail(TooManyChildren, i); }
         ChildCount const need{ children_of(row.kind) };
         if (has < need.min || has > need.max) { return fail(WrongChildren, i); }
         if (row.kind == Repeat && row.n == 0) { return fail(ZeroRepeats, i); }
         tree.nodes.push_back(node);           
      if (row.kind == Check) {
         if (row.what >= QUESTIONS.size()) { return fail(NoQuestion, i); }
         node.text = QUESTIONS[row.what].text;
      }
      if (row.kind == Act) {
         if (row.what >= ACTIONS.size()) { return fail(NoAction, i); }
         node.text = ACTIONS[row.what].text;
      }
   }
   return tree;
}


 
      
         
      
      