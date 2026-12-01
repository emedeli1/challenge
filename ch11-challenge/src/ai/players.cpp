// The players: their profiles, and the questions and actions of the leaves of the
// trees. A leaf of a table names them by their number (ai/players.hpp).
#include "players.hpp"
#include <cmp/entity.hpp>
#include <scn/rules.hpp>

namespace {

// Go to a point: Running on the way, Success once there
Status go(Context& c, Vec2 to, float near) {
   if ((to - c.ai.seen.me).length() < near) { return Status::Success; }
   c.ai.order.to    = to;
   c.ai.order.speed = c.ai.traits.walk;
   return Status::Running;
}

// What it shoots at: the nearest rival it sees; if it sees none, the mark
Vec2 target(Percept const& p) { return p.sees_rival ? p.rival : p.mark; }

} // namespace

// The profiles. The seed gives one to each number, the same in both teams
std::array<Profile, 3> const PROFILES {{
   //  name          walk   P   spread
     { "Ágil",       1.70f, 6,  6 }
   , { "Certero",    1.40f, 6,  2 }
   , { "Tranquilo",  1.55f, 10, 4 }
}};

std::array<Question, 3> const QUESTIONS {{
     { "¿Veo a un rival?"
     , [](Percept const& p) { return p.sees_rival; } }
   , { "¿Tengo a tiro un rival marcado?"        // I see it, or my squad just did
     , [](Percept const& p) { return p.sees_rival || p.marked; } }
   , { "¿Sabe la escuadra de un rival cerca?"
     , [](Percept const& p) { return p.squad_knows; } }
}};

// The actions. An action does what its name says: the conditions are questions of the
// tree. An action that lasts says when it is over: Success
std::array<Action, 6> const ACTIONS {{
     { "Ir a mi sitio de la zona", [](Context& c) {
          return go(c, c.ai.seen.spot, ARRIVE_DIST);
       } }
   , { "Vigilar la zona", [](Context& c) {       // standing, looking at their side
          c.ai.order.look = c.ai.seen.enemy_side;
          return Status::Running;
       } }
   , { "Moverme de lado", [](Context& c) {       // around its target, neither too
          Percept const& p{ c.ai.seen };           // close nor too far
          if (!p.sees_rival && !p.marked) { return Status::Failure; }
          Vec2 const  to{ target(p) - p.me };
          float const dist{ to.length() };
          Vec2 const  dir{ to.normalized() };
          float const side{ (c.now / 90 + c.ai.id) % 2 == 0 ? 1.0f : -1.0f };
          float const in{ dist < CLOSE ? -1.0f : dist > FAR ? 1.0f : 0.0f };
          Vec2 const  step{ Vec2{ -dir.y(), dir.x() } * side + dir * in };
          c.ai.order.to    = p.me + step.normalized() * 40.0f;
          c.ai.order.speed = c.ai.traits.walk;
          c.ai.order.look  = target(p);
          return Status::Running;
       } }
   , { "Disparar", [](Context& c) {              // one shot at its target, as soon
          Percept const& p{ c.ai.seen };           // as it has reloaded: Running while
          if (!p.sees_rival && !p.marked) { return Status::Failure; }   // it reloads
          c.ai.order.aim  = target(p);
          c.ai.order.look = target(p);
          if (!p.loaded) { return Status::Running; }
          c.ai.order.shoot = true;
          return Status::Success;
       } }
   , { "Pararme", [](Context& c) {
          c.ai.order.to    = c.ai.seen.me;
          c.ai.order.speed = 0.0f;
          return Status::Success;
       } }
   , { "Ir al aviso", [](Context& c) {           // where the squad saw a rival,
          c.ai.order.look = c.ai.seen.alert;       // looking that way
          return go(c, c.ai.seen.alert, 3 * ARRIVE_DIST);
       } }
}};
