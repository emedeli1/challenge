// Pruebas del ejercicio 5: de una línea a un perfil, con el nombre al final (parse_profile)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

// What is wrong with a line: the name of the problem, or "ninguno" if it is a profile
std::string wrong(std::string_view line) {
   auto const r{ parse_profile(line) };
   return r ? "ninguno" : std::string{ PARSE_PROBLEM_NAME[std::to_underlying(r.error())] };
}
std::string name_of(ParseProblem p) {
   return std::string{ PARSE_PROBLEM_NAME[std::to_underlying(p)] };
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 5: de una línea a un perfil" };
   using enum ParseProblem;

   t.p(1, "lo normal");
   {
      auto const r{ parse_profile("Rápido 2.4 5 6 110 70 70 100 70") };
      t.expect_true("una línea con sus 9 campos es un perfil", r.has_value()
                  , r ? "" : "error: " + name_of(r.error()));
      if (r) {
         t.expect("su nombre", std::string{ r->name.view() }, std::string{ "Rápido" });
         t.expect("su velocidad", r->walk, 2.4f);
         t.expect("P, cada cuánto piensa", r->think_every, 5);
         t.expect("R, cuánto tarda en reaccionar", r->react, 6);
         t.expect("los pesos, en orden: pelear, disparar, centro, curarse, descansar"
                , std::vector<int>{ r->weight.begin(), r->weight.end() }
                , std::vector<int>{ 110, 70, 70, 100, 70 });
      }
      auto const s{ parse_profile("  Cauto \t 2.1   5 6   80 90 110 110 100  ") };
      t.expect_true("los espacios y tabuladores de más no importan", s.has_value());
      if (s) { t.expect("... el nombre", std::string{ s->name.view() }, std::string{ "Cauto" }); }
      t.expect("faltan campos", wrong("Ana 2.0 5 6 1 1 1 1"), name_of(TooFewFields));
      t.expect("sobran campos", wrong("Ana 2.0 5 6 1 1 1 1 1 1"), name_of(TooManyFields));
      t.expect("un campo que no es un número", wrong("Ana rápido 5 6 1 1 1 1 1")
             , name_of(BadNumber));
      t.expect("un número fuera de su rango", wrong("Ana 9.0 5 6 1 1 1 1 1")
             , name_of(OutOfRange));
      t.expect("un nombre que no cabe", wrong("ABCDEFGHIJKLMNOP 2 5 6 1 1 1 1 1")
             , name_of(NameTooLong));
   }

   t.p(2, "los límites");
   {
      t.expect("la velocidad más baja, 0.5, vale", wrong("Ana 0.5 5 6 1 1 1 1 1"), "ninguno");
      t.expect("... y la más alta, 4.0", wrong("Ana 4.0 5 6 1 1 1 1 1"), "ninguno");
      t.expect("0.4 es poco", wrong("Ana 0.4 5 6 1 1 1 1 1"), name_of(OutOfRange));
      t.expect("4.1 es mucho", wrong("Ana 4.1 5 6 1 1 1 1 1"), name_of(OutOfRange));
      t.expect("P va de 1 a MAX_THINK (64): 1 vale", wrong("Ana 2 1 6 1 1 1 1 1"), "ninguno");
      t.expect("... 64 vale", wrong("Ana 2 64 6 1 1 1 1 1"), "ninguno");
      t.expect("... 0 no", wrong("Ana 2 0 6 1 1 1 1 1"), name_of(OutOfRange));
      t.expect("... 65 no", wrong("Ana 2 65 6 1 1 1 1 1"), name_of(OutOfRange));
      t.expect("R va de 0 a 60: 0 vale", wrong("Ana 2 5 0 1 1 1 1 1"), "ninguno");
      t.expect("... 60 vale", wrong("Ana 2 5 60 1 1 1 1 1"), "ninguno");
      t.expect("... 61 no", wrong("Ana 2 5 61 1 1 1 1 1"), name_of(OutOfRange));
      t.expect("un peso va de 0 a 300: 0 y 300 valen", wrong("Ana 2 5 6 0 300 0 300 0")
             , "ninguno");
      t.expect("... 301 no, y es el último campo", wrong("Ana 2 5 6 1 1 1 1 301")
             , name_of(OutOfRange));
      t.expect("... un peso negativo tampoco", wrong("Ana 2 5 6 1 -1 1 1 1")
             , name_of(OutOfRange));
      t.expect("un número pegado a letras no es un número", wrong("Ana 2 5x 6 1 1 1 1 1")
             , name_of(BadNumber));
      t.expect("un decimal en un campo entero tampoco", wrong("Ana 2 5.5 6 1 1 1 1 1")
             , name_of(BadNumber));
      t.expect("un nombre de 15 letras cabe", wrong("ABCDEFGHIJKLMNO 2 5 6 1 1 1 1 1")
             , "ninguno");
      t.expect("uno de 16 no cabe", wrong("ABCDEFGHIJKLMNOP 2 5 6 1 1 1 1 1")
             , name_of(NameTooLong));
      t.expect("primero se cuentan los campos: con faltas y un nombre largo, faltan"
             , wrong("ABCDEFGHIJKLMNOP 2 5"), name_of(TooFewFields));
      t.expect("después, los números: con un nombre largo y un número malo, el número"
             , wrong("ABCDEFGHIJKLMNOP x 5 6 1 1 1 1 1"), name_of(BadNumber));
      t.expect("... también si se sale de su rango", wrong("ABCDEFGHIJKLMNOP 9.0 5 6 1 1 1 1 1")
             , name_of(OutOfRange));
      t.expect("... y si el último peso es el malo", wrong("ABCDEFGHIJKLMNOP 2 5 6 1 1 1 1 301")
             , name_of(OutOfRange));
      t.expect("el nombre, al final: con todos los números bien, el nombre"
             , wrong("ABCDEFGHIJKLMNOP 2 5 6 1 1 1 1 1"), name_of(NameTooLong));
      t.expect("los números en orden: uno malo y otro fuera de rango, el primero"
             , wrong("Ana x 0 6 1 1 1 1 1"), name_of(BadNumber));
      t.expect("... y al revés"
             , wrong("Ana 9.0 y 6 1 1 1 1 1"), name_of(OutOfRange));
   }
}
