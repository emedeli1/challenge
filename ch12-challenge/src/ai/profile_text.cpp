// The profiles of the game: the text of profiles.txt, built into the program, read once.
#include "profile.hpp"
#include <cstdlib>
#include <exception>
#include <print>

//-----------------------------------------------------------------------------
// The profiles of the game: parsed once, the first time they are asked for. A text of
// the program that is wrong is a bug of the program: it says where, and it stops
//-----------------------------------------------------------------------------
std::vector<Profile> const&
profiles() {
   static std::vector<Profile> const all{ [] {
      auto loaded{ load_profiles(PROFILES_TEXT) };
      if (!loaded) {
         std::println(stderr, "profiles.txt está mal: línea {}, {}. Si la línea está bien "
                              "escrita, mira parse_profile (ejercicio 5) y split_fields "
                              "(ejercicio 8).", loaded.error().line
                    , PARSE_PROBLEM_NAME[static_cast<std::size_t>(loaded.error().problem)]);
         std::terminate();
      }
      if (loaded->empty()) {
         std::println(stderr, "El texto de los perfiles no da ningún perfil: mira "
                              "split_fields (ejercicio 8), que separa los campos de una "
                              "línea.");
         std::terminate();
      }
      return *loaded;
   }() };
   return all;
}

std::string_view const PROFILES_TEXT{
   "# name       walk   P   R    fight zone centre heal rest\n"
   "Rápido       2.4    5   6    110   70   70     100   70\n"
   "Tirador      2.1    5   6     60  135   80     100   90\n"
   "Cauto        2.1    5   6     80   90  110     110  100\n"
   "Bruto        2.2    5   6    150   70   60     100   80\n"
   "Equilibrado  2.2    5   6    100  100  100     100  100\n"
};
