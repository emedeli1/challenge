// Pruebas del ejercicio 12: un luchador de otro nivel, con topes (apply_level)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

Profile base_profile() {
   Profile p{};
   (void)p.name.assign("Base");
   p.walk        = 2.0f;
   p.think_every = 5;
   p.react       = 6;
   p.weight      = { 100, 90, 80, 70, 60 };
   return p;
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 12: un luchador de otro nivel" };

   t.p(1, "lo normal");
   {
      Profile const base{ base_profile() };
      Profile const nine{ apply_level(base, 9) };
      t.expect("el nivel 9 no cambia nada: P", nine.think_every, 5);
      t.expect("... R", nine.react, 6);
      t.expect("... la velocidad", nine.walk, 2.0f);
      Profile const five{ apply_level(base, 5) };
      t.expect("el nivel 5 piensa 4 ticks más tarde: 5 + 4", five.think_every, 9);
      t.expect("... reacciona 9 ticks más tarde: 6 + 9", five.react, 15);
      t.expect("... y anda al 90%: 2.0 x 90 / 100", five.walk, 1.8f);
      Profile const one{ apply_level(base, 1) };
      t.expect("el nivel 1: P + 12", one.think_every, 17);
      t.expect("... R + 24", one.react, 30);
      t.expect("... y anda al 70%", one.walk, 1.4f);
   }

   t.p(2, "los límites");
   {
      Profile const base{ base_profile() };
      Profile const zero{ apply_level(base, 0) };
      t.expect("un nivel por debajo de 1 es el 1: P", zero.think_every, 17);
      Profile const neg{ apply_level(base, -3) };
      t.expect("... también uno negativo: R", neg.react, 30);
      Profile const ten{ apply_level(base, 10) };
      t.expect("un nivel por encima de 9 es el 9: P", ten.think_every, 5);
      Profile const big{ apply_level(base, 1000) };
      t.expect("... aunque sea muy grande: R", big.react, 6);
      Profile slow{ base_profile() };
      slow.think_every = 60;
      slow.react       = 50;
      Profile const one{ apply_level(slow, 1) };
      t.expect("P no pasa de MAX_THINK (64): 60 + 12 se queda en 64", one.think_every, 64);
      t.expect("R no pasa de MAX_REACT (60): 50 + 24 se queda en 60", one.react, 60);
      Profile const five{ apply_level(slow, 5) };
      t.expect("justo en el tope: 60 + 4 = 64", five.think_every, 64);
      t.expect("por debajo del tope, suma entera: 50 + 9 = 59", five.react, 59);
      Profile const l{ apply_level(base, 3) };
      t.expect("los pesos no cambian con el nivel", std::vector<int>{ l.weight.begin(), l.weight.end() }
             , std::vector<int>{ 100, 90, 80, 70, 60 });
      t.expect("el nombre tampoco", std::string{ l.name.view() }, std::string{ "Base" });
      t.expect("el perfil original no cambia: P", base.think_every, 5);
   }
}
