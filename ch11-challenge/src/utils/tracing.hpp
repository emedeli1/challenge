#pragma once
// Tracing a match with no window: what --trace prints, and the fingerprint of the
// state. Every player decides with its tree (nobody touches the keys), so the same
// seed always gives the same match.
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <print>
#include <string_view>
#include <scn/rules.hpp>
#include <scn/scene_game.hpp>

namespace {

// The number in argv[i], or 2026 if there is none
std::uint32_t seed_arg(int argc, char** argv, int i) {
   if (argc <= i) { return 2026u; }
   return static_cast<std::uint32_t>(std::strtoul(argv[i], nullptr, 10));
}

// A "fingerprint" of the state: the same state, the same number.
// It mixes the data of the players, the balls and the points like FNV-1a
std::uint32_t fingerprint(SceneGame const& game) {
   std::uint32_t h{ 2166136261u };
   auto mix = [&h](std::uint32_t v) { h = (h ^ v) * 16777619u; };
   auto mix_pos = [&mix](Vec2 p) {
      mix(std::bit_cast<std::uint32_t>(p.x()));
      mix(std::bit_cast<std::uint32_t>(p.y()));
   };
   game.entities().for_each_matching(CMP_PLAYER, [&](Entity const& e) {
      mix(e.ai.id);
      mix_pos(e.phy.pos);
      mix(static_cast<std::uint32_t>(e.ai.result));
      for (std::uint32_t m : e.ai.memory.of) { mix(m); }
      mix(static_cast<std::uint32_t>(e.player.health));
   });
   game.balls().for_each([&](std::size_t i, Ball const& b) {
      mix(static_cast<std::uint32_t>(i));
      mix_pos(b.pos);
   });
   for (int t{}; t < TEAMS; t += 1) { mix(static_cast<std::uint32_t>(game.score(t))); }
   return h;
}

// What a player is doing, for the trace
std::string_view doing(SceneGame const& game, int id) {
   Entity const* e{ game.player(id) };
   if (!e) { return game.respawn_in(id) > 0 ? "fuera" : "-"; }
   if (e->ai.order.doing.empty()) { return "-"; }
   return e->ai.order.doing;
}

int trace(int ticks, SceneGame game) {
   for (int t{ 1 }; t <= ticks && !game.over(); t += 1) {
      game.update(Input{});
      if (t % 300 != 0) { continue; }
      std::print("tick {:5}  azul {:4}  rojo {:4} |", game.tick(), game.score(0)
               , game.score(1));
      for (int id{}; id < MAX_PLAYERS; id += 1) {
         std::print(" {}", doing(game, id).substr(0, 10));
         if (id == PER_TEAM - 1) { std::print(" |"); }
      }
      std::println("");
   }
   std::println("tick {}: azul {}, rojo {}", game.tick(), game.score(0), game.score(1));
   std::println("huella del estado: {:08x}", fingerprint(game));
   return 0;
}

} // namespace
