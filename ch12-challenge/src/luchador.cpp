// Your fighter against a given one, with no window: the profile in luchador.txt (loaded
// with load_profiles) and the tree MY_TREE (ai/mi_luchador.cpp), over 100 seeds and on
// both sides. It tells how often it wins, and what it spends its time on.
//
//   ./luchador [file] [rival]
//   rival: "ataque" (default: always attack) or the name of a profile of the game
#include <algorithm>
#include <cstdlib>
#include <map>
#include <print>
#include <string>
#include <utility>
#include <vector>
#include <ai/my_fighter.hpp>
#include <ai/trees.hpp>
#include <scn/scene_game.hpp>

namespace {

constexpr int SEEDS{ 100 };
constexpr int GOAL{ 60 };          // % of wins to beat the always-attack fighter

struct Outcome {
   int  winner{ -1 };
   std::map<std::string, int> doing{};      // ticks spent on each action (mine)
};

Outcome play(std::uint32_t seed, Brain const& mine, Brain const& other, int my_side) {
   Brain const& blue{ my_side == 0 ? mine : other };
   Brain const& red{ my_side == 0 ? other : mine };
   SceneGame game{ seed, blue, red };
   Outcome out{};
   while (!game.over()) {
      game.update(Keys{});
      if (Entity const* e{ game.fighter(my_side) }) {
         out.doing[std::string{ e->ai.order.doing }] += 1;
      }
   }
   out.winner = game.winner();
   return out;
}

} // namespace

int main(int argc, char** argv) {
   std::string const path{ argc > 1 ? argv[1] : "luchador.txt" };
   std::string const rival{ argc > 2 ? argv[2] : "ataque" };

   auto const mine{ load_my_profile(path) };
   if (!mine) {
      std::println(stderr, "{}", mine.error());
      return 1;
   }
   Brain const me{ .tree = &MY_TREE, .profile = *mine, .level = MAX_LEVEL };

   Brain other{ .tree = &ATTACK_TREE, .profile = profiles()[4], .level = MAX_LEVEL };
   std::string other_name{ "«Siempre al ataque»" };
   if (rival != "ataque") {
      auto const found{ std::ranges::find_if(profiles(), [&](Profile const& p) {
         return p.name.view() == rival;
      }) };
      if (found == profiles().end()) {
         std::println(stderr, "No conozco el luchador «{}». Los del juego:", rival);
         for (Profile const& p : profiles()) { std::println(stderr, "   {}", p.name.view()); }
         return 1;
      }
      other      = { .tree = &UTILITY_TREE, .profile = *found, .level = MAX_LEVEL };
      other_name = std::format("«{}», con utilidad", rival);
   }

   int wins{}, draws{}, total{};
   std::map<std::string, int> doing{};
   for (int k{}; k < SEEDS; k += 1) {
      for (int side{}; side < 2; side += 1) {
         Outcome const o{ play(1000u + static_cast<std::uint32_t>(k), me, other, side) };
         wins  += o.winner == side ? 1 : 0;
         draws += o.winner < 0 ? 1 : 0;
         total += 1;
         for (auto const& [what, ticks] : o.doing) { doing[what] += ticks; }
      }
   }
   int const percent{ (200 * wins + 100 * draws) / (2 * total) };
   std::println("Tu luchador «{}» (árbol «{}») contra {}", mine->name.view(), MY_TREE.name
              , other_name);
   std::println("{} partidas, cada semilla por los dos lados: ganas {} y empatas {} ({}%)"
              , total, wins, draws, percent);
   if (rival == "ataque") {
      std::println("{} Objetivo: ganar el {}% o más a «Siempre al ataque»"
                 , percent >= GOAL ? "✅" : "❌", GOAL);
   }

   long sum{};
   for (auto const& [what, ticks] : doing) { sum += ticks; }
   std::vector<std::pair<int, std::string>> share{};
   for (auto const& [what, ticks] : doing) {
      share.push_back({ static_cast<int>(1000L * ticks / sum), what.empty() ? "-" : what });
   }
   std::ranges::sort(share, std::greater<>{});
   std::println("A qué dedica el tiempo:");
   for (auto const& [per_mille, what] : share) {
      if (per_mille >= 10) { std::println("   {:5.1f}%  {}", per_mille / 10.0, what); }
   }
   return 0;
}
