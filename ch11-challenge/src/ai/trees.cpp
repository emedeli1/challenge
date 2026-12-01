// The tables of the trees: one row per node, the children above their parent, the root
// the last row. A leaf names its question or action by its number (ai/players.hpp).
// Change a table, build and play: the code of the nodes does not change.
#include "trees.hpp"
#include <array>
#include <ai/players.hpp>

namespace {

using enum NodeKind;

// The squad: it fights at the rivals it sees AND at the ones its squad has just marked,
// moving (Parallel) and in bursts of 3 (Repeat). If it sees nobody, it goes where its
// squad saw a rival, if it is near; and if not, it takes the zone
constexpr std::array<BtNodeDesc, 13> SQUAD_ROWS {{
     /*  0 */ { .kind = Check,    .what = MARKED }
   , /*  1 */ { .kind = Act,      .what = SHOOT }
   , /*  2 */ { .kind = Repeat,   .name = "Ráfaga", .n = 3, .children = { 1 } }
   , /*  3 */ { .kind = Act,      .what = STRAFE }
   , /*  4 */ { .kind = Parallel, .name = "Disparar moviéndome", .children = { 2, 3 } }
   , /*  5 */ { .kind = While,    .name = "MIENTRAS", .children = { 0, 4 } }
   , /*  6 */ { .kind = Check,    .what = SQUAD_KNOWS }
   , /*  7 */ { .kind = Act,      .what = GO_TO_ALERT }
   , /*  8 */ { .kind = While,    .name = "MIENTRAS", .children = { 6, 7 } }
   , /*  9 */ { .kind = Act,      .what = GO_TO_SPOT }
   , /* 10 */ { .kind = Act,      .what = GUARD_ZONE }
   , /* 11 */ { .kind = Sequence, .name = "Tomar la zona", .children = { 9, 10 } }
   , /* 12 */ { .kind = Priority, .name = "Escuadra", .children = { 5, 8, 11 } }
}};

// Each one on its own: it stops to shoot at the nearest rival it sees, and if it sees
// nobody, it takes the zone. It does not look at its squad
constexpr std::array<BtNodeDesc, 9> LONE_ROWS {{
     /* 0 */ { .kind = Check,    .what = SEES_RIVAL }
   , /* 1 */ { .kind = Act,      .what = STOP }
   , /* 2 */ { .kind = Act,      .what = SHOOT }
   , /* 3 */ { .kind = Sequence, .name = "Disparar quieto", .children = { 1, 2 } }
   , /* 4 */ { .kind = While,    .name = "MIENTRAS", .children = { 0, 3 } }
   , /* 5 */ { .kind = Act,      .what = GO_TO_SPOT }
   , /* 6 */ { .kind = Act,      .what = GUARD_ZONE }
   , /* 7 */ { .kind = Sequence, .name = "Tomar la zona", .children = { 5, 6 } }
   , /* 8 */ { .kind = Priority, .name = "Cada uno a lo suyo", .children = { 4, 7 } }
}};

} // namespace

TreeTable const SQUAD_TREE{ "Escuadra", SQUAD_ROWS };
TreeTable const LONE_TREE{ "Cada uno a lo suyo", LONE_ROWS };
