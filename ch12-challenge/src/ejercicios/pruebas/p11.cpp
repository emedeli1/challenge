// Pruebas del ejercicio 11: cuánto cansa lo que hace (fatigue_after)
#include <ejercicios/pruebas/prueba.hpp>

int main() {
   Prueba t{ "Ejercicio 11: cuánto cansa lo que hace" };
   using enum Effort;

   t.p(1, "lo normal");
   {
      t.expect("golpear cansa 200", fatigue_after(500, Strike), 700);
      t.expect("disparar, 100", fatigue_after(500, Shot), 600);
      t.expect("saltar, 50", fatigue_after(500, Jump), 550);
      t.expect("andar, 5", fatigue_after(500, Walk), 505);
      t.expect("estar parado descansa 2", fatigue_after(500, Idle), 498);
      t.expect("descansar de verdad, 40", fatigue_after(500, Rest), 460);
   }

   t.p(2, "los límites");
   {
      t.expect("el cansancio no baja de 0: 10 menos 40", fatigue_after(10, Rest), 0);
      t.expect("... ni parado: 1 menos 2", fatigue_after(1, Idle), 0);
      t.expect("en 0, descansar sigue en 0", fatigue_after(0, Rest), 0);
      t.expect("no pasa de FATIGUE_MAX (10000): 9900 más 200", fatigue_after(9900, Strike)
             , FATIGUE_MAX);
      t.expect("... ni andando", fatigue_after(FATIGUE_MAX, Walk), FATIGUE_MAX);
      t.expect("llegar justo al máximo: 9800 más 200", fatigue_after(9800, Strike), FATIGUE_MAX);
      t.expect("estando al máximo, descansar baja", fatigue_after(FATIGUE_MAX, Rest)
             , FATIGUE_MAX - 40);
   }
}
