//========================================================================================
// Ejercicio 7: a la inversa: una lista que crece
//
// TIENES QUE REESCRIBIR: NameList, menos contains, como pide el enunciado.
//
// 1. Pasa aquí tu código del papel, tal cual, y borra la marca ❂❂ Rewrite ❂❂.
// 2. Ejecuta `make ej07`: las pruebas P1 y P2.
// 3. Si algo falla, corrígelo y explica cada cambio con su comentario:
//    `// FIX <tipo><nº>: <motivo>` (N, E, S o F, como dice la rúbrica).
// El juego no usa este ejercicio: solo sus pruebas.
//========================================================================================
#pragma once
#include <array>
#include <string_view>
#include <vector>
#include <ai/agent.hpp>

namespace mine {

struct NameList {
   // ❂❂ Rewrite ❂❂ the code of this struct (contains is already right)
   static constexpr std::size_t CAPACITY{ 4 };

   // Adds a name at the end. False if it cannot be added
   [[nodiscard]] bool add(std::string_view text) {
      Name name{}; // Fix F: No estaba esta linea
      if (!name.assign(text)) { return false; }
      names_.push_back(name); //Fix E: Cambie text a name
      return true;
   }

   // Is there a name with exactly those letters?
   [[nodiscard]] bool contains(std::string_view text) const {
      for (std::size_t i{}; i < size(); i += 1) {
         if (names_[i].view() == text) { return true; }
      }
      return false;
   }

   [[nodiscard]] std::size_t size() const { return names_.size(); }

private:
   std::vector<Name> names_{};
};

} // namespace mine