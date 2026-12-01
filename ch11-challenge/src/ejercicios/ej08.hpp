//========================================================================================
// Ejercicio 8: el vigía, que recuerda al último rival que vio
//
// TIENES QUE COMPLETAR ALGO: mine::Lookout, en ❂❂ Your code ❂❂.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej08`: las pruebas P1 y P2. Hasta que escribas todo lo que pide el
//    enunciado, las pruebas no compilan: el compilador dice qué falta.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// El juego no usa este tipo: es una versión pequeña de lo que hace una escuadra.
//========================================================================================
#pragma once
#include <man/man_entity.hpp>

namespace mine {

struct Lookout {
   EntityRef rec{};

   void see(EntityManager const& EM, Entity& rival) {
      rec = EM.ref(rival);
   }

   void forget(){
      rec = EntityRef{}; //FIX F LINEA NUEVA
   }

   bool still_there(EntityManager const& EM){
      if(EM.get(rec) != nullptr){
         return true;
      }
      return false;
   }
};

} // namespace mine
