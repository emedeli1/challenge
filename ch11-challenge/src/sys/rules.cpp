// Rules system: the zone and the points, and the players that come back.
//   - the zone: a team that is alone in it (at least one of its players inside, and
//     none of the others) scores a point every tick
//   - a player that is out comes back at its base, RESPAWN_TICKS later: a NEW entity,
//     with a new memory of the tree
// paint: a player is hit. One hit less; with none left, it is out: its entity is
// destroyed (its slot is free, one generation more) and its time to come back starts.
#include <array>
#include <scn/level.hpp>
#include <scn/rules.hpp>
#include <scn/scene_game.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::rules_update() {
   Box const zone{ ZONE_POS - ZONE_SIZE * 0.5f, ZONE_POS + ZONE_SIZE * 0.5f };
   std::array<int, TEAMS> inside{};
   EM_.for_each_matching(CMP_PLAYER, [&](Entity const& e) {
      if (zone.overlaps(e.col.box_at(e.phy.pos))) { inside[e.player.team] += 1; }
   });
   holder_ = -1;
   if (inside[0] > 0 && inside[1] == 0) { holder_ = 0; }
   if (inside[1] > 0 && inside[0] == 0) { holder_ = 1; }
   if (holder_ >= 0) { score_[holder_] += 1; }

   for (int id{}; id < MAX_PLAYERS; id += 1) {
      if (respawn_[id] == 0) { continue; }
      respawn_[id] -= 1;
      if (respawn_[id] == 0) { new_player(id); }
   }
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::paint(Entity& e) {
   e.player.health -= 1;
   if (e.player.health > 0) { return; }
   respawn_[e.ai.id] = RESPAWN_TICKS;
   EM_.destroy_entity(e);
}
