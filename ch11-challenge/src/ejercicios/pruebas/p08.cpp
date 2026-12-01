// Pruebas del ejercicio 8: corrige al vigía que recuerda al último rival
#include <ejercicios/pruebas/prueba.hpp>
#include <ejercicios/ej08.hpp>

int main() {
   Prueba t{ "Ejercicio 8: el vigía que recuerda al último rival que vio" };

   t.p(1, "lo normal");
   {
      EntityManager EM{ 8 };
      Entity& r{ EM.new_entity(CMP_PLAYER) };
      mine::Lookout look;
      t.expect("sin haber visto a nadie, no hay nadie", look.still_there(EM), false);
      look.see(EM, r);
      t.expect("ha visto a un rival: sigue en la partida", look.still_there(EM), true);
      EM.destroy_entity(r);
      t.expect("el rival sale de la partida: ya no está", look.still_there(EM), false);
   }
   {
      EntityManager EM{ 8 };
      Entity& a{ EM.new_entity(CMP_PLAYER) };
      Entity& b{ EM.new_entity(CMP_PLAYER) };
      mine::Lookout look;
      look.see(EM, a);
      look.see(EM, b);
      EM.destroy_entity(a);
      t.expect("recuerda solo al último que vio: si sale el otro, sigue", look.still_there(EM)
             , true);
      look.forget();
      t.expect("si lo olvida, ya no hay nadie aunque siga en la partida"
             , look.still_there(EM), false);
   }

   t.p(2, "los límites");
   {
      EntityManager EM{ 8 };
      Entity& r{ EM.new_entity(CMP_PLAYER) };
      mine::Lookout look;
      look.see(EM, r);
      EM.destroy_entity(r);
      Entity& other{ EM.new_entity(CMP_PLAYER) };       // the same slot
      t.expect("el rival sale y otro ocupa su hueco: el que vio ya no está"
             , look.still_there(EM), false);
      look.see(EM, other);
      t.expect("si ve al nuevo, ese sí está", look.still_there(EM), true);
   }
   {
      EntityManager EM{ 8 };
      mine::Lookout look;
      look.forget();
      t.expect("olvidar sin haber visto a nadie no rompe nada", look.still_there(EM), false);
   }
}
