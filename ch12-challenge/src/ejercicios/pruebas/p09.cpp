// Pruebas del ejercicio 9: variar un perfil, con otro orden y otros porcentajes (vary)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

Profile base_profile() {
   Profile p{};
   (void)p.name.assign("Base");
   p.walk        = 2.0f;
   p.think_every = 5;
   p.react       = 6;
   p.weight      = { 100, 100, 100, 100, 100 };
   return p;
}

std::vector<int> weights_of(Profile const& p) {
   return std::vector<int>{ p.weight.begin(), p.weight.end() };
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 9: el mismo estilo, nunca dos luchadores iguales" };

   t.p(1, "lo normal");
   {
      Profile const base{ base_profile() };
      Profile const a{ vary(base, 7, 0) };
      t.expect("semilla 7, luchador 0: los pesos", weights_of(a)
             , std::vector<int>{ 113, 105, 118, 101, 85 });
      t.expect("... la velocidad", a.walk, 1.84f);
      t.expect("... R", a.react, 7);
      Profile const b{ vary(base, 7, 1) };
      t.expect("la misma semilla, luchador 1: otros pesos", weights_of(b)
             , std::vector<int>{ 101, 93, 99, 81, 92 });
      t.expect("... otra velocidad", b.walk, 1.82f);
      t.expect("... otro R", b.react, 5);
      Profile const c{ vary(base, 7, 0) };
      t.expect("la misma semilla y el mismo luchador dan lo mismo", weights_of(c)
             , weights_of(a));
      t.expect("lo que no se varía queda igual: el nombre", std::string{ a.name.view() }
             , std::string{ "Base" });
      t.expect("... P", a.think_every, 5);
   }

   t.p(2, "los límites");
   {
      Profile const base{ base_profile() };
      Profile const a{ vary(base, 2026, 1) };
      t.expect("otra semilla (2026), luchador 1", weights_of(a)
             , std::vector<int>{ 82, 91, 96, 88, 94 });
      t.expect("... y su velocidad", a.walk, 1.92f);
      t.expect("... y su R", a.react, 6);
      t.expect("el perfil original no cambia: sigue con 100 en cada peso", weights_of(base)
             , std::vector<int>{ 100, 100, 100, 100, 100 });

      Profile low{};
      low.walk   = 4.0f;
      low.react  = 1;
      low.weight = { 0, 1, 300, 50, 100 };
      Profile const l{ vary(low, 5, 2) };
      t.expect("con enteros, el 0 y el 1 se quedan en 0, y el 300 llega a 312"
             , weights_of(l), std::vector<int>{ 0, 0, 312, 53, 117 });
      t.expect("R nunca baja de 1, aunque el sorteo diga un tick menos", l.react, 1);
      t.expect("la velocidad se varía de 90% a 110%", l.walk, 3.84f);
   }
}
