#pragma once
// The tables of the trees: how each fighter decides (ai/trees.cpp). Change a table,
// build and play: the code of the nodes does not change.
#include <span>
#include <ai/bt.hpp>

struct TreeTable {
   std::string_view            name;
   std::span<BtNodeDesc const> rows;
};

// UTILITY: it weighs what to do. ALWAYS_ATTACK: it goes for the rival and strikes
extern TreeTable const UTILITY_TREE;
extern TreeTable const ATTACK_TREE;
// Yours: the fighter of luchador.txt decides with it (ai/mi_luchador.cpp)
extern TreeTable const MY_TREE;
