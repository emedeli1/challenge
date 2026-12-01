//========================================================================================
// Ejercicio 5: avisar a la escuadra, y si no hay sitio, sustituir al más viejo
//
// TIENES QUE COMPLETAR ALGO: Blackboard::report, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej05`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej05`.
//========================================================================================
#include <ai/squad.hpp>

void
Blackboard::report(Sighting const& s) {
   for( Sighting& known: sightings)
   {
      if(known.used() && known.who == s.who)
      {
         known = s;
         return;
      }
   }
   Sighting* place {&sightings[0]};
   for( Sighting& k: sightings)
   {
      if(!k.used())
      {
         place = &k;
         break; //fix E: estaba puesto return n vez de break.
      }
      if(k.tick < place->tick)
      {
         place = &k;
      }
      
   }
   *place = s; //fix E: estaba puesto dentro del for y no fuera
}
