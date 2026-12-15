// Pruebas del ejercicio 6: a la inversa, solo el primer fallo (mine::check_first)
#include <ejercicios/pruebas/prueba.hpp>

namespace mine {
std::vector<ParseError> check_first(std::string_view text);
}

int main() {
   Prueba t{ "Ejercicio 6: a la inversa, solo el primer fallo" };
   using enum ParseProblem;

   t.p(1, "lo normal");
   {
      std::string_view const ok{ "# c\nA 2 5 6 1 1 1 1 1\n\nB 2 5 6 1 1 1 1 1\n" };
      t.expect("un texto sin fallos no da ninguno", mine::check_first(ok)
             , std::vector<ParseError>{});
      std::string_view const two{ "A 2 5 6 1 1 1 1 1\nB 2 5\n# c\nC x 5 6 1 1 1 1 1\nD 2 5 6 1 1 1 1 1\n" };
      t.expect("dos líneas mal: solo el primer fallo, con su línea"
             , mine::check_first(two)
             , std::vector<ParseError>{ { TooFewFields, 2 } });
   }

   t.p(2, "los límites");
   {
      t.expect("un texto vacío no tiene fallos", mine::check_first(""), std::vector<ParseError>{});
      t.expect("la última línea sin salto de línea también se mira"
             , mine::check_first("A 2 5 6 1 1 1 1 1\nB 2 5 6 1 1 1 1 999")
             , std::vector<ParseError>{ { OutOfRange, 2 } });
      t.expect("todas las líneas mal: solo la primera"
             , mine::check_first("a\nb 1\nc 1 2\n")
             , std::vector<ParseError>{ { TooFewFields, 1 } });
      t.expect("los comentarios y las líneas vacías no son fallos, pero cuentan líneas"
             , mine::check_first("# c\n\n   \nA 2 5\n")
             , std::vector<ParseError>{ { TooFewFields, 4 } });
      t.expect("el primero es el primero, aunque haya otro de otro problema después"
             , mine::check_first("X 2 5 6 1 1 1 1 1\nY x 5 6 1 1 1 1 1\nZ 2 5 6 1 1 1 1 301\n")
             , std::vector<ParseError>{ { BadNumber, 2 } });
   }
}
