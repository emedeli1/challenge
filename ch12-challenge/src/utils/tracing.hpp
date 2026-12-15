#pragma once
// Tracing a match with no window: what --trace prints, and the fingerprint of the
// state. Both fighters decide with their trees (nobody touches the keys), so the same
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
// It mixes the data of the fighters, the orbs, the items and the stocks like FNV-1a
std::uint32_t fingerprint(SceneGame const& game) {
   std::uint32_t h{ 2166136261u };
   auto mix = [&h](std::uint32_t v) { h = (h ^ v) * 16777619u; };
   auto mix_pos = [&mix](Vec2 p) {
      mix(std::bit_cast<std::uint32_t>(p.x()));
      mix(std::bit_cast<std::uint32_t>(p.y()));
   };
   game.entities().for_each_matching(CMP_FIGHTER, [&](Entity const& e) {
      mix(e.ai.id);
      mix_pos(e.phy.pos);
      mix(static_cast<std::uint32_t>(e.ai.result));
      for (std::uint32_t m : e.ai.memory.of) { mix(m); }
      mix(static_cast<std::uint32_t>(e.fighter.damage));
      mix(static_cast<std::uint32_t>(e.ai.fatigue));
   });
   game.entities().for_each_matching(CMP_ITEM, [&](Entity const& e) { mix_pos(e.phy.pos); });
   game.orbs().for_each([&](std::size_t i, Orb const& o) {
      mix(static_cast<std::uint32_t>(i));
      mix_pos(o.pos);
   });
   for (int s{}; s < SIDES; s += 1) { mix(static_cast<std::uint32_t>(game.stocks(s))); }
   return h;
}

// What a fighter is doing, for the trace
std::string_view doing(SceneGame const& game, int side) {
   Entity const* e{ game.fighter(side) };
   if (!e) { return game.respawn_in(side) > 0 ? "fuera" : "-"; }
   if (e->ai.order.doing.empty()) { return "-"; }
   return e->ai.order.doing;
}

int damage_of(SceneGame const& game, int side) {
   Entity const* e{ game.fighter(side) };
   return e ? e->fighter.damage : 0;
}

int trace(int ticks, SceneGame game) {
   for (int t{ 1 }; t <= ticks && !game.over(); t += 1) {
      game.update(Keys{});
      if (t % 300 != 0) { continue; }
      std::print("tick {:5} |", game.tick());
      for (int s{}; s < SIDES; s += 1) {
         std::print(" {} {:3}% x{} {:<18.18} |", s == 0 ? "azul" : "rojo", damage_of(game, s)
                  , game.stocks(s), doing(game, s));
      }
      std::println("");
   }
   std::println("tick {}: azul {} vidas {}%, rojo {} vidas {}%", game.tick(), game.stocks(0)
              , damage_of(game, 0), game.stocks(1), damage_of(game, 1));
   std::println("huella del estado: {:08x}", fingerprint(game));
   return 0;
}

} // namespace
