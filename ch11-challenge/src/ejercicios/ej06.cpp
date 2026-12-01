//========================================================================================
// Ejercicio 6: el mejor aviso para mí, el más reciente
//
// TIENES QUE COMPLETAR ALGO: Blackboard::best_for, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej06`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej06`.
//========================================================================================
#include <ai/squad.hpp>

Sighting const*
Blackboard::best_for(Vec2 me) const {
   Sighting const* best{ nullptr };
   for (Sighting const& s : sightings){ //Fix: E Sighting& a Sightingconst&
      if(!s.used()){continue;} // Fix: N return continue;
      if(best == nullptr || s.tick > best->tick){ // Fix: F comprobar con nullptr
         best = &s; //Fix: E best& = s en vez de best = &s
      }
      if(s.tick == best->tick){
         if((me-s.where).length2()<(me-best->where).length2()){
            best = &s;
         }
      }
   }
   return best;
}