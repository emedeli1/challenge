// AI system: every player thinks with the tree of its team and does its order. It
// sets where it wants to go (phy.vel); moving it is the job of the physics system.
//
// Its rhythm: a player only thinks once every P ticks (traits.think_every). Between two
// thoughts, it goes on doing the order its tree left. To be fair, every tick a
// different player goes first (turn_).
//
// Each part of a player's tick is in its own file of src/sys/ (ai_*.cpp)
#include <scn/scene_game.hpp>
#include <sys/ai.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::ai_update() {
   for (int k{}; k < MAX_PLAYERS; k += 1) {
      int const id{ (turn_ + k) % MAX_PLAYERS };
      EM_.for_each_matching(CMP_AI, [&](Entity& e) {
         if (e.ai.id == id) { agent_tick(e); }
      });
   }
   turn_ = (turn_ + 1) % MAX_PLAYERS;
}

//-----------------------------------------------------------------------------
// One player, one tick: think if it is time, and act
//-----------------------------------------------------------------------------
void
SceneGame::agent_tick(Entity& e) {
   AiComponent& ai{ e.ai };
   if (e.player.reload > 0) { e.player.reload -= 1; }
   if (e.player.manual) { return; }                     // the keys move it
   if (ai.think_in > 0) { ai.think_in -= 1; }
   if (ai.think_in == 0) {
      think(e);
      ai.think_in = ai.traits.think_every;
   }
   act(e);
}

//-----------------------------------------------------------------------------
// Think: perceive, and run the tree of its team from the root. The tree leaves it an
// order; if the whole tree fails, the order is to stay where it is
//-----------------------------------------------------------------------------
void
SceneGame::think(Entity& e) {
   AiComponent& ai{ e.ai };
   perceive(e);
   ai.order = { .doing = "", .to = e.phy.pos, .speed = 0.0f };
   ai.last  = {};
   std::uint8_t const team{ e.player.team };
   Context ctx{ .ai = ai, .squad = squads_[team], .now = tick_ };
   ai.result = trees_[team].run(ctx);
}
