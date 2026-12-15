//========================================================================================
// Ejercicio 6: a la inversa: solo el primer fallo
//
// TIENES QUE REESCRIBIR: check_first, el código de la función, como pide el enunciado.
//
// 1. Pasa aquí tu código del papel, tal cual, y borra la marca ❂❂ Rewrite ❂❂.
// 2. Ejecuta `make ej06`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// El juego no usa este ejercicio: solo sus pruebas.
//========================================================================================
#include <optional>
#include <vector>
#include <algorithm>
#include <ai/profile.hpp>

namespace mine {

std::vector<ParseError>
check_first(std::string_view text) {
   // ❂❂ Rewrite ❂❂ the code of this function
   std::vector<ParseError> errors{};
   std::size_t line_number{};
   while (!text.empty()) {
      std::size_t const end{ text.find('\n') };
      std::string_view const line{ text.substr(0, end) };
      text.remove_prefix(std::min(text.size(), line.size() + 1));
      line_number += 1;
      Fields const f{ split_fields(line) };
      if (f.count == 0 || f.of[0].starts_with('#')) { continue; }
      auto const p{ parse_profile(line) };
      if (!p) { errors.push_back({ p.error(), line_number }); 
      return errors;   
   }
   }
   return errors;
}

} // namespace mine
