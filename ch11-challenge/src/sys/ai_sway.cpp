// Sway: how many degrees the aim of a player is off right now. There are no dice: it is
// the pulse of its hand, and it only depends on how the player is and on the clock.
//   - the STATE says how WIDE the sway is (sway_width): the spread of its profile, and
//     one more spread for each stress. It has two: it is hurt (it has been hit) and it
//     is walking
//   - the CLOCK says WHERE the aim is inside that width (sway): from one side to the
//     other and back (a triangle wave), one step a tick, a whole sweep every PULSE
//     ticks. Each player has its own phase (5 ticks per number): they do not sway all
//     together
// Still and unhurt, the aim goes from -spread to +spread degrees. Walking and hurt, from
// -3 spread to +3 spread. The same player, in the same state, at the same tick, always
// sways the same: it can be learned, and it can be calculated.
#include <scn/rules.hpp>
#include <scn/scene_game.hpp>
//-----------------------------------------------------------------------------
// The width of the sway, in degrees, to each side: what the state of the player says
//-----------------------------------------------------------------------------
int
SceneGame::sway_width(Entity const& e) const {
   int const hurt{ e.player.health < HEALTH ? 1 : 0 };
   int const walking{ e.phy.vel.length2() > 0.0f ? 1 : 0 };
   return e.ai.traits.spread * (1 + hurt + walking);
}
//-----------------------------------------------------------------------------
// The sway now, in degrees: where the clock puts the aim inside its width
//-----------------------------------------------------------------------------
int
SceneGame::sway(Entity const& e) const {
   int const t{ (static_cast<int>(tick_) + 5 * e.ai.id) % PULSE };   // 0 .. PULSE - 1
   // The sweep: -PULSE/4 .. +PULSE/4 and back, one step a tick
   int const wave{ t <= PULSE / 2 ? t - PULSE / 4 : 3 * PULSE / 4 - t };
   return sway_width(e) * wave / (PULSE / 4);
}
