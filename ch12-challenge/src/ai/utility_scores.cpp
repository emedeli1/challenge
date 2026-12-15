// The scores of the options: their considerations, as DATA. Every consideration is an
// input (what it looks at) and a curve (how much it matters). The weight of the profile
// goes first. To change how a fighter weighs an option: change a curve, or a weight.
#include "utility.hpp"

namespace {

using enum CurveKind;
using enum Input;

//  option      what it looks at   curve:  kind  x0   y0   x1   y1
// Fight: close, the rival is weak (damaged) and near an edge, and it is sure of itself and
// fresh
constexpr std::array<Consideration, 5> FIGHT {{
     { Distance,    { Linear,    80, 100, 420,   0 } }     // the nearer, the better
   , { RivalDamage, { Linear,     0,  40, 100, 100 } }     // the weaker the rival, the more
   , { RivalEdge,   { Linear,    20, 100, 200,  60 } }     // a hit near an edge may knock out
   , { Confidence,  { Linear,    15,  10,  55, 100 } }     // it needs some nerve
   , { Fatigue,     { Linear,    60, 100, 100,  40 } }     // a tired fighter wants less
}};
// Zone: at a range (not close, not far): shoot from there
constexpr std::array<Consideration, 4> ZONE {{
     { Distance,    { Linear,    70,   0, 220, 100 } }     // not too close
   , { Distance,    { Linear,   380, 100, 560,   0 } }     // not too far
   , { Height,      { Linear,    24, 100,  60,   0 } }     // at its height: an orb flies flat
   , { Fatigue,     { Linear,    60, 100, 100,  40 } }
}};
// Centre: hurt, and near an edge (where a hit would knock it out): back to the middle
constexpr std::array<Consideration, 3> CENTRE {{
     { MyDamage,    { Linear,    30,   0,  90, 100 } }     // the more damage, the more
   , { MyEdge,      { Linear,    40, 100, 160,   0 } }     // the nearer an edge, the more
   , { Distance,    { Linear,    80, 100, 320,  20 } }     // the rival is near: it is urgent
}};
// Heal: an item near, and hurt
constexpr std::array<Consideration, 2> HEAL {{
     { ItemDist,    { Linear,    40, 100, 450,   0 } }
   , { MyDamage,    { Linear,    10,   0,  70, 100 } }
}};
// Rest: tired, and with the rival far enough
constexpr std::array<Consideration, 2> REST {{
     { Fatigue,     { Quadratic, 20,   0,  60, 100 } }
   , { Distance,    { Linear,    40,   0, 150, 100 } }
}};

} // namespace

std::array<ScoreDef, 5> const SCORES {{
     { "Pelear",       Opt::Fight,   FIGHT }
   , { "Disparar",     Opt::Zone,    ZONE }
   , { "Al centro",    Opt::Centre,  CENTRE }
   , { "Curarse",      Opt::Heal,    HEAL }
   , { "Descansar",    Opt::Rest,    REST }
}};
