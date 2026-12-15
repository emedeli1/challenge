// The tables of the trees: one row per node, the children above their parent, the root
// the last row. A leaf names its question or action by its number (ai/players.hpp); a
// Utility names the score of each child by its number (ai/utility.hpp).
#include "trees.hpp"
#include <array>
#include <ai/players.hpp>
#include <ai/utility.hpp>

namespace {

using enum NodeKind;

// First of all, if it is off the stage it comes back. If not, it WEIGHS what to do:
//   fight (go to the rival and strike), shoot from a range, go back to the centre, go
//   for the heal item or rest. If nothing is worth anything, it keeps watch
constexpr std::array<BtNodeDesc, 15> UTILITY_ROWS {{
     /*  0 */ { .kind = Check,    .what = OFF_STAGE }
   , /*  1 */ { .kind = Act,      .what = RECOVER }
   , /*  2 */ { .kind = While,    .name = "MIENTRAS", .children = { 0, 1 } }
   , /*  3 */ { .kind = Act,      .what = APPROACH }
   , /*  4 */ { .kind = Act,      .what = STRIKE }
   , /*  5 */ { .kind = Sequence, .name = "Pelear", .children = { 3, 4 } }
   , /*  6 */ { .kind = Act,      .what = SHOOT }
   , /*  7 */ { .kind = Act,      .what = KEEP_RANGE }
   , /*  8 */ { .kind = Parallel, .name = "Disparar de lejos", .children = { 6, 7 } }
   , /*  9 */ { .kind = Act,      .what = GO_CENTRE }
   , /* 10 */ { .kind = Act,      .what = TAKE_ITEM }
   , /* 11 */ { .kind = Act,      .what = REST }
   , /* 12 */ { .kind = Utility,  .name = "¿Qué hago?", .children = { 5, 8, 9, 10, 11 }
             , .scores = { S_FIGHT, S_ZONE, S_CENTRE, S_HEAL, S_REST } }
   , /* 13 */ { .kind = Act,      .what = GUARD }
   , /* 14 */ { .kind = Priority, .name = "Luchador", .children = { 2, 12, 13 } }
}};

// Always the same: it comes back if it is off the stage, and if not, it goes for the
// rival and strikes. It does not shoot, heal, rest or go back to the centre
constexpr std::array<BtNodeDesc, 7> ATTACK_ROWS {{
     /* 0 */ { .kind = Check,    .what = OFF_STAGE }
   , /* 1 */ { .kind = Act,      .what = RECOVER }
   , /* 2 */ { .kind = While,    .name = "MIENTRAS", .children = { 0, 1 } }
   , /* 3 */ { .kind = Act,      .what = APPROACH }
   , /* 4 */ { .kind = Act,      .what = STRIKE }
   , /* 5 */ { .kind = Sequence, .name = "Pelear", .children = { 3, 4 } }
   , /* 6 */ { .kind = Priority, .name = "Siempre al ataque", .children = { 2, 5 } }
}};

} // namespace

TreeTable const UTILITY_TREE{ "Con utilidad", UTILITY_ROWS };
TreeTable const ATTACK_TREE{ "Siempre al ataque", ATTACK_ROWS };
