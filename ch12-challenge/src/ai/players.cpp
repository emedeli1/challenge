// The questions and the actions of the leaves of the trees. An action does what its
// name says: the conditions are questions of the tree. An action that lasts is Running
// and says when it is over: Success.
#include "players.hpp"
#include <algorithm>
#include <cmath>
#include <cmp/entity.hpp>
#include <scn/level.hpp>
#include <scn/rules.hpp>

namespace {

[[nodiscard]] std::int32_t sign(std::int32_t v) { return v > 0 ? 1 : v < 0 ? -1 : 0; }
[[nodiscard]] std::int32_t absolute(std::int32_t v) { return v < 0 ? -v : v; }
[[nodiscard]] std::int32_t whole(float v) { return static_cast<std::int32_t>(v); }

// The rival is where a strike reaches it
bool in_reach(Percept const& p) {
   return p.rival_here && absolute(p.dx) <= REACH_AI && absolute(p.dy) <= REACH_DY;
}
// ...or where an orb does: some way away, and at its height (an orb flies flat)
bool in_shot(Percept const& p) {
   return p.rival_here && absolute(p.dx) >= SHOT_MIN && absolute(p.dx) <= SHOT_MAX
       && absolute(p.dy) <= 24;
}

// Walk to x, but never off the stage (a fighter does not walk off it on purpose)
void walk_to(Context& c, float x) {
   c.ai.order.move = true;
   c.ai.order.to   = std::clamp(x, STAGE_LEFT + 10.0f, STAGE_RIGHT - 10.0f);
}
// Look at the rival
void face_rival(Context& c) { c.ai.order.face = sign(c.ai.seen.dx); }

} // namespace

std::array<Question, 8> const QUESTIONS {{
     { "¿Estoy fuera del escenario?"
     , [](Percept const& p) { return p.off_stage; } }
   , { "¿Está el rival fuera del escenario?"
     , [](Percept const& p) { return p.rival_off_stage; } }
   , { "¿Lo tengo al alcance?"
     , [](Percept const& p) { return in_reach(p); } }
   , { "¿Lo tengo a tiro?"
     , [](Percept const& p) { return in_shot(p); } }
   , { "¿Hay un objeto?"
     , [](Percept const& p) { return p.item_here; } }
   , { "¿Estoy muy tocado?"
     , [](Percept const& p) { return p.damage >= 80; } }
   , { "¿Estoy cansado?"
     , [](Percept const& p) { return p.fatigue >= 70; } }
   , { "¿El rival está a punto de caer?"
     , [](Percept const& p) { return p.rival_damage >= 90; } }
}};

std::array<Action, 9> const ACTIONS {{
     { "Volver al escenario", [](Context& c) {
          Percept const& p{ c.ai.seen };
          if (!p.off_stage) { return Status::Success; }
          // Under the platform it cannot go up: first out to the side, then up
          bool const under{ p.me.x() > STAGE_LEFT && p.me.x() < STAGE_RIGHT };
          float const side{ p.me.x() < STAGE_MID ? STAGE_LEFT - 30.0f : STAGE_RIGHT + 30.0f };
          c.ai.order.move = true;
          c.ai.order.to   = under ? side : STAGE_MID;
          if (p.me.y() > STAGE_TOP + 5.0f && !under) { c.ai.order.jump = true; }
          return Status::Running;
       } }
   , { "Acercarme", [](Context& c) {
          Percept const& p{ c.ai.seen };
          if (!p.rival_here) { return Status::Failure; }
          if (in_reach(p)) { return Status::Success; }
          walk_to(c, p.rival.x());
          face_rival(c);
          // The rival is up on a small platform: jump when it is just above
          if (p.dy < -50 && p.grounded && absolute(p.dx) < 140) {
             c.ai.order.jump = true;
          }
          return Status::Running;
       } }
   , { "Golpear", [](Context& c) {
          Percept const& p{ c.ai.seen };
          if (!in_reach(p)) { return Status::Failure; }
          face_rival(c);
          if (!p.melee_ready) { return Status::Running; }      // it waits to recover
          c.ai.order.strike = true;
          return Status::Success;
       } }
   , { "Disparar", [](Context& c) {
          Percept const& p{ c.ai.seen };
          if (!in_shot(p)) { return Status::Failure; }
          face_rival(c);
          if (!p.shot_ready) { return Status::Running; }
          c.ai.order.shoot = true;
          return Status::Success;
       } }
   , { "Mantener la distancia", [](Context& c) {   // not too close, not too far
          Percept const& p{ c.ai.seen };
          if (!p.rival_here) { return Status::Failure; }
          face_rival(c);
          if (p.dist < 170)      { walk_to(c, p.me.x() - 70.0f * static_cast<float>(sign(p.dx))); }
          else if (p.dist > 290) { walk_to(c, p.rival.x()); }
          return Status::Running;
       } }
   , { "Ir al centro", [](Context& c) {             // far from the edges, looking at the rival
          Percept const& p{ c.ai.seen };
          if (absolute(whole(p.me.x() - STAGE_MID)) < 25) { return Status::Success; }
          walk_to(c, STAGE_MID);
          face_rival(c);
          return Status::Running;
       } }
   , { "Ir al objeto", [](Context& c) {
          Percept const& p{ c.ai.seen };
          if (!p.item_here) { return Status::Success; }       // it is gone: done
          walk_to(c, p.item.x());
          if (p.item.y() < p.me.y() - 40.0f && p.grounded
              && std::abs(p.item.x() - p.me.x()) < 60.0f) {
             c.ai.order.jump = true;
          }
          return Status::Running;
       } }
   , { "Descansar", [](Context& c) {                // standing, looking at the rival
          Percept const& p{ c.ai.seen };
          if (p.fatigue < 15) { return Status::Success; }
          face_rival(c);
          return Status::Running;
       } }
   , { "Vigilar", [](Context& c) {                  // near the middle, on its guard
          Percept const& p{ c.ai.seen };
          walk_to(c, STAGE_MID + (p.rival_here ? 40.0f * static_cast<float>(sign(p.dx)) : 0.0f));
          face_rival(c);
          return Status::Running;
       } }
}};
