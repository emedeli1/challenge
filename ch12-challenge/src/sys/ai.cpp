// AI system: every fighter thinks with its tree and does its order. It sets what it
// wants to do (its order); the fighters system and the physics system move it.
//
// Its rhythm: a fighter only thinks once every P ticks (traits.think_every). What its
// tree decides does not become its order until R ticks later (traits.react): it reacts
// late, like a person. Both grow with its fatigue. Between two thoughts, it goes on
// doing its order. To be fair, every tick a different fighter goes first (turn_).
//
// Each part of a fighter's tick is in its own file of src/sys/ (ai_*.cpp)
#include <scn/scene_game.hpp>
#include <sys/ai.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::ai_update() {
   for (int k{}; k < SIDES; k += 1) {
      int const id{ (turn_ + k) % SIDES };
      EM_.for_each_matching(CMP_AI, [&](Entity& e) {
         if (e.ai.id == id) { agent_tick(e); }
      });
   }
   turn_ = (turn_ + 1) % SIDES;
}

//-----------------------------------------------------------------------------
// One fighter, one tick: its fatigue, think if it is time, react if it is time, and act
//-----------------------------------------------------------------------------
void
SceneGame::agent_tick(Entity& e) {
   AiComponent& ai{ e.ai };
   ai.fatigue = fatigue_after(ai.fatigue, e.fighter.effort);
   ai.traits  = tired(ai.base, ai.fatigue / 100);
   if (!e.fighter.manual) {
      if (ai.think_in > 0) { ai.think_in -= 1; }
      if (ai.think_in == 0) {
         think(e);
         ai.think_in = ai.traits.think_every;
      }
      if (ai.react_in > 0) {
         ai.react_in -= 1;
         if (ai.react_in == 0) { ai.order = ai.pending; }
      }
   }
   act(e);
}

//-----------------------------------------------------------------------------
// Think: perceive, and run the tree of its side from the root. The actions write what
// they decide in the order, so the order it was doing is kept, and the decision is
// scheduled (R ticks later it becomes the order). If the whole tree fails, it decides
// nothing: it stays where it is
//-----------------------------------------------------------------------------
void
SceneGame::think(Entity& e) {
   AiComponent& ai{ e.ai };
   perceive(e);
   Order const doing{ ai.order };
   ai.order = {};
   ai.last  = {};
   Context ctx{ .ai = ai, .now = tick_ };
   ai.result = trees_[ai.id].run(ctx);
   Order const decided{ ai.order };
   ai.order = doing;
   schedule(ai, decided);
}
