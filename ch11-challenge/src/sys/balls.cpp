// Balls system: first every ball flies (balls_fly), then every ball that reaches a
// player paints it (balls_hit). A ball ends (release) in either part.
#include <scn/scene_game.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::balls_update() {
   balls_fly();
   balls_hit();
}
