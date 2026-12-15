// The CPU levels: a table, one row per level (1: a beginner, 9: an expert). The level
// slows the thinking and the reaction and, for the lowest, the speed.
#include "humanity.hpp"

std::array<LevelMod, 9> const LEVELS {{
     { 12, 24,  70 }      // level 1
   , { 10, 20,  75 }
   , {  8, 16,  80 }
   , {  6, 12,  85 }
   , {  4,  9,  90 }
   , {  3,  6,  95 }
   , {  2,  4, 100 }
   , {  1,  2, 100 }
   , {  0,  0, 100 }      // level 9
}};
