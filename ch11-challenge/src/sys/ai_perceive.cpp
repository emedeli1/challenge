// Perceive: what a player knows when it thinks (its Percept). The tree only looks at
// this snapshot.
//   - itself: where it is, if it has reloaded, its place in the zone
//   - its blackboard: old sightings go away, and so do the rivals that are out (their
//     reference no longer gives an entity: EntityManager::get)
//   - the rivals it sees: it REPORTS every one of them to its blackboard, and
//     remembers the nearest
//   - what its squad knows: the best sighting of the blackboard for it (perceive_squad)
#include <ai/squad.hpp>
#include <scn/level.hpp>
#include <scn/rules.hpp>
#include <scn/scene_game.hpp>
#include <sys/ai.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::perceive(Entity& e) {
   std::uint8_t const team{ e.player.team };
   std::size_t const  k{ static_cast<std::size_t>(e.ai.id % PER_TEAM) };
   Blackboard&        squad{ squads_[team] };
   Percept p{};
   p.me         = e.phy.pos;
   p.loaded     = e.player.reload == 0;
   p.spot       = team == 0 ? BLUE_SPOTS[k] : mirror(BLUE_SPOTS[k]);
   p.enemy_side = BASES[1 - team];

   squad.forget(tick_);
   squad.forget_gone(EM_);

   float nearest{ SIGHT * SIGHT };
   EM_.for_each_matching(CMP_PLAYER, [&](Entity const& r) {
      if (r.player.team == team || !sees(e, r.phy.pos)) { return; }
      squad.report({ .who = EM_.ref(r), .where = r.phy.pos, .tick = tick_ });
      float const d2{ (r.phy.pos - p.me).length2() };
      if (d2 <= nearest) {
         nearest      = d2;
         p.sees_rival = true;
         p.rival      = r.phy.pos;
      }
   });

   perceive_squad(e, p);
   e.ai.seen = p;
}

//-----------------------------------------------------------------------------
// Does player e see the point target? Near enough, in front of it (inside its cone)
// and with no wall in between. Very near, it hears it: it does not need to look
//-----------------------------------------------------------------------------
bool
SceneGame::sees(Entity const& e, Vec2 target) const {
   Vec2 const  to{ target - e.phy.pos };
   float const d2{ to.length2() };
   if (d2 > SIGHT * SIGHT) { return false; }
   bool const front{ to.normalized().dot(e.ai.facing) >= half_cone_cos(CONE) };
   if (d2 > HEAR * HEAR && !front) { return false; }
   return line_of_sight(e.phy.pos, target);
}
