// Rules system: knock outs, coming back, and the heal items.
//   - a fighter whose centre leaves BLAST is knocked out: one stock less. Its entity is
//     destroyed (its slot is free, one generation more). If it has stocks left, it
//     comes back RESPAWN_TICKS later: a NEW entity, with a new memory of the tree, no
//     damage and a shield
//   - the items come when the plan of the seed says: one at a time. It lasts ITEM_TICKS;
//     the fighter that touches it heals HEAL_AMOUNT of damage
#include <algorithm>
#include <scn/level.hpp>
#include <scn/scene_game.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::rules_update() {
   EM_.for_each_matching(CMP_FIGHTER, [&](Entity& e) {
      Box const centre{ e.phy.pos, e.phy.pos };
      if (centre.inside(BLAST)) { return; }
      int const side{ e.fighter.side };
      stocks_[static_cast<std::size_t>(side)] -= 1;
      respawn_[static_cast<std::size_t>(side)]
         = stocks_[static_cast<std::size_t>(side)] > 0 ? RESPAWN_TICKS : 0;
      EM_.destroy_entity(e);
   });
   for (int side{}; side < SIDES; side += 1) {
      auto const s{ static_cast<std::size_t>(side) };
      if (respawn_[s] == 0) { continue; }
      respawn_[s] -= 1;
      if (respawn_[s] == 0) { new_fighter(side, RESPAWN_AT, SHIELD_TICKS); }
   }

   if (next_item_ < plan_.size() && tick_ >= plan_[next_item_].tick) {
      if (!item()) { new_item(plan_[next_item_].spot); }
      next_item_ += 1;
   }
   EM_.for_each_matching(CMP_ITEM, [&](Entity& it) {
      it.item.ticks -= 1;
      if (it.item.ticks <= 0) {
         EM_.destroy_entity(it);
         return;
      }
      EM_.for_each_matching(CMP_FIGHTER, [&](Entity& f) {
         if (!it.cmp.empty() && it.col.box_at(it.phy.pos).overlaps(f.col.box_at(f.phy.pos))) {
            f.fighter.damage = std::max(0, f.fighter.damage - HEAL_AMOUNT);
            EM_.destroy_entity(it);
         }
      });
   });
}
