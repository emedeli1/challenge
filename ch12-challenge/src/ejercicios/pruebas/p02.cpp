// Pruebas del ejercicio 2: a la inversa, multiplicar (mine::score_product)
#include <ejercicios/pruebas/prueba.hpp>

namespace mine {
std::int32_t score_product(ScoreDef const& def, Percept const& p, Profile const& prof);
}

int main() {
   Prueba t{ "Ejercicio 2: a la inversa, multiplicar" };
   using enum CurveKind;

   std::array<Consideration, 2> const cs {{
        { Input::Distance,    { Linear, 80, 100, 420, 0 } }
      , { Input::RivalDamage, { Linear, 0, 40, 100, 100 } }
   }};
   ScoreDef const def{ "prueba", Opt::Fight, cs };

   t.p(1, "lo normal");
   {
      Percept p{};
      p.dist         = 250;                       // 50%
      p.rival_damage = 50;                        // 70%
      t.expect("peso 120, 50% y 70%: 120 x 50 / 100 = 60, y 60 x 70 / 100 = 42"
             , mine::score_product(def, p, weights(120, 0, 0, 0, 0)), 42);
      p.dist         = 80;                        // 100%
      t.expect("la distancia sube a 100%: 120 x 100 / 100 = 120, y 120 x 70 / 100 = 84"
             , mine::score_product(def, p, weights(120, 0, 0, 0, 0)), 84);
      p.dist         = 250;
      t.expect("con peso 50: 50 x 50 / 100 = 25, y 25 x 70 / 100 = 17"
             , mine::score_product(def, p, weights(50, 0, 0, 0, 0)), 17);
   }

   t.p(2, "los límites");
   {
      Percept p{};
      p.dist         = 500;                       // 0%
      p.rival_damage = 100;                       // 100%
      t.expect("una consideración de 0 deja la opción en 0"
             , mine::score_product(def, p, weights(200, 0, 0, 0, 0)), 0);
      ScoreDef const none{ "sin consideraciones", Opt::Rest, {} };
      t.expect("sin consideraciones, vale su peso"
             , mine::score_product(none, p, weights(0, 0, 0, 0, 77)), 77);
      Percept q{};
      std::array<Consideration, 2> const thirds {{
           { Input::Fatigue, { Step, 0, 33, 0, 33 } }
         , { Input::Fatigue, { Step, 0, 50, 0, 50 } }
      }};
      ScoreDef const th{ "tercios", Opt::Heal, thirds };
      t.expect("con enteros, paso a paso: 100 x 33 / 100 = 33, y 33 x 50 / 100 = 16"
             , mine::score_product(th, q, weights(0, 0, 0, 100, 0)), 16);
      t.expect("con peso 150: 150 x 33 / 100 = 49, y 49 x 50 / 100 = 24"
             , mine::score_product(th, q, weights(0, 0, 0, 150, 0)), 24);
   }
}
