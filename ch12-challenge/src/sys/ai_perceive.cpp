// Perceive: what a fighter knows when it thinks (its Percept). The tree only looks at
// this snapshot. Everything is known: the stage is small and open. What makes a fighter
// slow is not what it sees but WHEN: P, and then R.
//   - itself: where it is, its damage, its stocks, its fatigue, its mood, what it can do
//   - the rival: where it is, its damage, and whether it is off the stage (if it is out,
//     waiting to come back, there is no rival)
//   - the heal item, if there is one
#include <algorithm>
#include <cmath>
#include <ai/humanity.hpp>
#include <scn/level.hpp>
#include <scn/scene_game.hpp>
#include <sys/ai.hpp>

namespace {

[[nodiscard]] std::int32_t whole(float v) { return static_cast<std::int32_t>(v); }

// Pixels from x to the nearest edge of the main platform (0 if it is outside it)
std::int32_t edge_distance(float x) {
   float const d{ std::min(x - STAGE_LEFT, STAGE_RIGHT - x) };
   return d < 0.0f ? 0 : whole(d);
}

} // namespace

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::perceive(Entity& e) {
   FighterComponent const& f{ e.fighter };
   int const               rival_side{ 1 - f.side };
   Percept p{};
   p.me          = e.phy.pos;
   p.grounded    = f.grounded;
   p.jumps       = f.jumps;
   p.off_stage   = is_off_stage(e.phy.pos, f.grounded);
   bool const free{ f.stun == 0 && f.strike == 0 && f.shooting == 0 };
   p.melee_ready = free && f.cooldown == 0;
   p.shot_ready  = free && f.shot_cooldown == 0;
   p.damage      = f.damage;
   p.stocks      = stocks_[f.side];
   p.fatigue     = e.ai.fatigue / 100;
   p.rival_stocks = stocks_[rival_side];

   Entity const* r{ fighter(rival_side) };
   p.rival_here = r != nullptr;
   if (r) {
      p.rival           = r->phy.pos;
      p.dx              = whole(r->phy.pos.x() - e.phy.pos.x());
      p.dy              = whole(r->phy.pos.y() - e.phy.pos.y());
      p.dist            = whole((r->phy.pos - e.phy.pos).length());
      p.rival_damage    = r->fighter.damage;
      p.rival_off_stage = is_off_stage(r->phy.pos, r->fighter.grounded);
   }
   p.edge       = edge_distance(e.phy.pos.x());
   p.rival_edge = r ? edge_distance(r->phy.pos.x()) : 9999;
   p.confidence = mood(p.stocks, p.rival_stocks, p.damage, p.rival_damage);

   if (Entity const* it{ item() }) {
      p.item_here = true;
      p.item      = it->phy.pos;
      p.item_dist = whole((it->phy.pos - e.phy.pos).length());
   } else {
      p.item_dist = 9999;
   }
   e.ai.seen = p;
}
