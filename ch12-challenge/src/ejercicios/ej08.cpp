//========================================================================================
// Ejercicio 8: los campos de una línea, también con comas
//
// TIENES QUE CONSTRUIR: split_fields, con las líneas del enunciado, como en tu papel.
//
// 1. Pasa aquí tu código del papel, tal cual.
// 2. Ejecuta `make ej08`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// 4. Juega con tu versión: `make run CON=ej08`.
//========================================================================================
#include <ai/profile.hpp>

Fields
split_fields(std::string_view line) {
   Fields f{};
   std::size_t i{};
   while (i < line.size()) {
      while (i < line.size() && is_sep(line[i]))
      {
         i += 1;
      }
      std::size_t start{i};
      while (i < line.size() && !is_sep(line[i]))
      {
         i += 1;
      }
      if (i == start) { break; }
      if (f.count < MAX_FIELDS) { f.of[f.count] = line.substr(start, i - start); }
      f.count += 1;
   }
   return f;
}