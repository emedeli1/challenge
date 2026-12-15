// Reads the file of your fighter and loads its profile with load_profiles (the same
// function that loads the profiles of the game). If the file is not there, or it has
// an error, or it has no profile, it says so. load_profiles uses your split_fields and
// your parse_profile: when they are not finished, the file looks wrong even if it is not.
#include "my_fighter.hpp"
#include <format>
#include <fstream>
#include <sstream>
#include <ai/profile.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
std::expected<Profile, std::string>
load_my_profile(std::string const& path) {
   std::ifstream file{ path };
   if (!file) {
      return std::unexpected{ std::format("No encuentro {}. Ejecuta make desde la carpeta"
                                          " del proyecto.", path) };
   }
   std::ostringstream text{};
   text << file.rdbuf();
   auto const loaded{ load_profiles(text.str()) };
   if (!loaded) {
      auto const& e{ loaded.error() };
      return std::unexpected{ std::format("{}, línea {}: {}. Si la línea está bien escrita, "
              "mira parse_profile (ejercicio 5) y split_fields (ejercicio 8).", path, e.line
              , PARSE_PROBLEM_NAME[static_cast<std::size_t>(e.problem)]) };
   }
   if (loaded->empty()) {
      return std::unexpected{ std::format("{} no tiene ningún perfil. Si tiene una línea, "
              "mira split_fields (ejercicio 8): separa los campos de una línea.", path) };
   }
   return loaded->front();
}
