// Fighters system: the timers of every fighter and what its body does in them.
//   - the strike: it lasts STRIKE_TICKS. In the ticks STRIKE_FROM to STRIKE_TO its hit
//     box (in front of it) hurts the rival, once. Then it cannot strike for a while
//   - the shot: it lasts SHOT_TICKS; in the tick SHOT_AT an orb is born in front of it
//   - the stun: a fighter that has been hit cannot act; it slows down while it flies
//   - the shield of a fighter that has just come back
#include <scn/level.hpp>
#include <scn/scene_game.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::fighters_update() {
   // To be fair, every tick a different fighter goes first (turn_): two strikes that
   // touch in the same tick would otherwise always be won by the one that comes first
   for (int k{}; k < SIDES; k += 1) {
      int const side{ (turn_ + k) % SIDES };
      EM_.for_each_matching(CMP_FIGHTER, [&](Entity& e) {
         if (e.fighter.side == side) { fighter_tick(e); }
      });
   }
}

//-----------------------------------------------------------------------------
// One fighter, one tick: its timers, and what its body does in them
//-----------------------------------------------------------------------------
void
SceneGame::fighter_tick(Entity& e) {
   FighterComponent& f{ e.fighter };
   if (f.cooldown > 0)      { f.cooldown -= 1; }
   if (f.shot_cooldown > 0) { f.shot_cooldown -= 1; }
   if (f.shield > 0)        { f.shield -= 1; }
   if (f.stun > 0) {
      f.stun   -= 1;
      e.phy.vel = { e.phy.vel.x() * STUN_DRAG, e.phy.vel.y() };
   }
   if (f.strike > 0) {
      std::int32_t const elapsed{ STRIKE_TICKS - f.strike };
      if (elapsed >= STRIKE_FROM && elapsed <= STRIKE_TO && !f.hit_done) {
         strike_hit(e);
      }
      f.strike -= 1;
      if (f.strike == 0) { f.cooldown = STRIKE_COOLDOWN; }
   }
   if (f.shooting > 0) {
      if (SHOT_TICKS - f.shooting == SHOT_AT) { spawn_orb(e); }
      f.shooting -= 1;
      if (f.shooting == 0) { f.shot_cooldown = SHOT_COOLDOWN; }
   }
}

//-----------------------------------------------------------------------------
// The hit box of a strike: in front of the fighter, STRIKE_REACH from its edge. It
// hurts the other fighter if it touches it and it has no shield
//-----------------------------------------------------------------------------
void
SceneGame::strike_hit(Entity& attacker) {
   FighterComponent& f{ attacker.fighter };
   float const dir{ static_cast<float>(f.face) };
   Vec2 const  centre{ attacker.phy.pos + Vec2{ dir * (FIGHTER_W / 2 + STRIKE_REACH / 2), 0.0f } };
   Vec2 const  half{ STRIKE_REACH / 2, STRIKE_HEIGHT / 2 };
   Box const   box{ centre - half, centre + half };
   EM_.for_each_matching(CMP_FIGHTER, [&](Entity& victim) {
      if (victim.fighter.side == f.side || victim.fighter.shield > 0 || f.hit_done) { return; }
      if (!box.overlaps(victim.col.box_at(victim.phy.pos))) { return; }
      f.hit_done = true;
      hit(victim, f.face, STRIKE_DAMAGE, STRIKE_KB_BASE, STRIKE_KB_GROW);
   });
}

//-----------------------------------------------------------------------------
// A new orb in front of the shooter, flying the way it looks
//-----------------------------------------------------------------------------
void
SceneGame::spawn_orb(Entity const& shooter) {
   float const dir{ static_cast<float>(shooter.fighter.face) };
   (void)orbs_.alloc({ .pos   = shooter.phy.pos + Vec2{ dir * (FIGHTER_W / 2 + ORB_RADIUS + 2), -4.0f }
                     , .vel   = Vec2{ dir * ORB_SPEED, 0.0f }
                     , .side  = shooter.fighter.side
                     , .ticks = ORB_TICKS });
}
