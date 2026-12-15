// Pruebas del ejercicio 8: los campos de una línea, también con comas (split_fields)
#include <ejercicios/pruebas/prueba.hpp>

namespace {

std::string field(Fields const& f, std::size_t i) { return std::string{ f.of[i] }; }

// Is the view inside the line? (it looks at the line's own letters: no copy)
bool inside(std::string_view view, std::string_view line) {
   return view.data() >= line.data()
       && view.data() + view.size() <= line.data() + line.size();
}

} // namespace

int main() {
   Prueba t{ "Ejercicio 8: los campos de una línea" };

   t.p(1, "lo normal");
   {
      std::string const line{ "Rápido 2.4 5" };
      Fields const f{ split_fields(line) };
      t.expect("tres campos", f.count, std::size_t{ 3 });
      t.expect("el primero", field(f, 0), std::string{ "Rápido" });
      t.expect("el segundo", field(f, 1), std::string{ "2.4" });
      t.expect("el tercero", field(f, 2), std::string{ "5" });
      t.expect_true("cada campo es una vista de la propia línea (no una copia)"
                  , inside(f.of[0], line) && inside(f.of[1], line) && inside(f.of[2], line));
      std::string const commas{ "Rápido,2.4,5" };
      Fields const c{ split_fields(commas) };
      t.expect("las comas también separan: tres campos", c.count, std::size_t{ 3 });
      t.expect("... el primero, sin la coma", field(c, 0), std::string{ "Rápido" });
      t.expect("... el segundo", field(c, 1), std::string{ "2.4" });
      std::string const mixed{ "  uno ,\t dos,,tres, " };
      Fields const g{ split_fields(mixed) };
      t.expect("espacios, tabuladores y comas de sobra, también al principio y al final"
             , g.count, std::size_t{ 3 });
      t.expect("... el segundo", field(g, 1), std::string{ "dos" });
      t.expect("... el tercero, sin la coma", field(g, 2), std::string{ "tres" });
   }

   t.p(2, "los límites");
   {
      t.expect("una línea vacía no tiene campos", split_fields("").count, std::size_t{ 0 });
      t.expect("solo separadores, tampoco", split_fields(" ,\t, ").count, std::size_t{ 0 });
      t.expect("un solo campo", split_fields("uno").count, std::size_t{ 1 });
      t.expect("un campo con comas alrededor", field(split_fields(",,uno,"), 0)
             , std::string{ "uno" });
      t.expect("... y es el único", split_fields(",,uno,").count, std::size_t{ 1 });
      t.expect("la última palabra, aunque acabe justo al final de la línea"
             , field(split_fields("a,b"), 1), std::string{ "b" });

      std::string twelve;
      for (std::size_t i{}; i < MAX_FIELDS; i += 1) { twelve += (i ? "," : "") + std::to_string(i); }
      Fields const f{ split_fields(twelve) };
      t.expect("MAX_FIELDS (12) campos caben todos", f.count, MAX_FIELDS);
      t.expect("... el último", field(f, MAX_FIELDS - 1), std::string{ "11" });

      std::string fifteen{ twelve + ",12 13 14" };
      Fields const g{ split_fields(fifteen) };
      t.expect("con más de 12, count dice cuántos hay de verdad: 15", g.count, std::size_t{ 15 });
      t.expect("... y se guardan los 12 primeros: el último guardado", field(g, MAX_FIELDS - 1)
             , std::string{ "11" });
   }
}
