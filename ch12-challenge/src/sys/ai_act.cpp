// Act: every tick, the fighter does its order. It walks to its x (and stops when it
// arrives), it looks where the order says, and it jumps, strikes or shoots when it has
// been told to and it can (once). A fighter that is sent flying, or in the middle of a
// strike or a shot, does nothing else: it is committed.
// It also writes down its effort of this tick, for its fatigue (humanity.hpp).
#include <ai/players.hpp>
#include <scn/rules.hpp>
#include <scn/scene_game.hpp>
#include <sys/ai.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::act(Entity& e) {
   FighterComponent& f{ e.fighter };
   Order&            o{ e.ai.order };
   Effort            effort{ o.doing == ACTIONS[REST].text ? Effort::Rest : Effort::Idle };
   auto more = [&](Effort what) {
      if (static_cast<int>(what) > static_cast<int>(effort)) { effort = what; }
   };

   bool const free{ f.stun == 0 && f.strike == 0 && f.shooting == 0 };
   if (free) {
      std::int32_t dir{};
      if (o.move) {
         float const d{ o.to - e.phy.pos.x() };
         dir = d > ARRIVE_BAND ? 1 : d < -ARRIVE_BAND ? -1 : 0;
      }
      if (dir != 0) { more(Effort::Walk); }
      if (o.face != 0)  { f.face = o.face; }
      else if (dir != 0) { f.face = dir; }
      e.phy.vel = { static_cast<float>(dir) * e.ai.traits.walk, e.phy.vel.y() };

      if (o.jump) {
         if (f.jumps > 0) {
            float const speed{ f.grounded ? JUMP_SPEED : AIR_JUMP_SPEED };
            e.phy.vel  = { e.phy.vel.x(), -speed };
            f.jumps   -= 1;
            f.grounded = false;
            more(Effort::Jump);
         }
         o.jump = false;
      }
      if (o.strike && f.cooldown == 0) {
         f.strike   = STRIKE_TICKS;
         f.hit_done = false;
         o.strike   = false;
         e.phy.vel  = { 0.0f, e.phy.vel.y() };
         more(Effort::Strike);
      } else if (o.shoot && f.shot_cooldown == 0) {
         f.shooting = SHOT_TICKS;
         o.shoot    = false;
         e.phy.vel  = { 0.0f, e.phy.vel.y() };
         more(Effort::Shot);
      }
   } else if (f.stun == 0) {
      e.phy.vel = { 0.0f, e.phy.vel.y() };         // committed: it stands still
   }
   f.effort = effort;
}
