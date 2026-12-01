#pragma once
// The tables of the trees: how each team plays (ai/trees.cpp). Change a table, build
// and play: the code of the nodes does not change.
#include <span>
#include <ai/bt.hpp>

struct TreeTable {
   std::string_view           name;
   std::span<BtNodeDesc const> rows;
};

// SQUAD: together. LONE: each one on its own
extern TreeTable const SQUAD_TREE;
extern TreeTable const LONE_TREE;
