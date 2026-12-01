#include "scene_game.hpp"
#include <cstdio>
#include <exception>
#include <print>
#include <ai/players.hpp>
#include "level.hpp"

// The most entities alive at once must fit in the manager: the walls (both halves and
// the crate), the zone, the two bases and the players
static_assert(2 * HALF_WALLS.size() + 1 + 1 + 2 + MAX_PLAYERS <= MAX_ENTITIES);

namespace {

void new_wall(EntityManager& EM, Wall const& w) {
   Entity& e{ EM.new_entity(CMP_RENDER | CMP_COLLIDER) };
   e.phy.pos = { w.x + w.w / 2, w.y + w.h / 2 };
   e.col     = { .size = { w.w, w.h }, .kind = ColliderKind::Solid };
   e.ren     = { .shape = Shape::Wall, .color = 0 };
}

// A spot that does not move and that nothing stops: the zone, a base
void new_spot(EntityManager& EM, CmpMask tag, Shape shape, Vec2 pos, Vec2 size
            , std::uint8_t color) {
   Entity& e{ EM.new_entity(CMP_RENDER | CMP_COLLIDER | tag) };
   e.phy.pos = pos;
   e.col     = { .size = size, .kind = ColliderKind::Sensor };
   e.ren     = { .shape = shape, .color = color };
}

// The tree of a table. A table that is wrong is a bug of the game: it says what and
// where, and it stops
BehaviourTree tree_from(TreeTable const& t) {
   auto built{ build_bt(t.rows) };
   if (!built) {
      BuildError const& e{ built.error() };
      std::println(stderr, "El árbol «{}» está mal: fila {}, {}", t.name, e.row
                 , PROBLEM_NAME[static_cast<std::size_t>(e.problem)]);
      std::terminate();
   }
   return *built;
}

} // namespace

//-----------------------------------------------------------------------------
// The field is made of entities too. The two trees are built once, from their tables:
// all the players of a team run the same one
//-----------------------------------------------------------------------------
SceneGame::SceneGame(std::uint32_t seed, TreeTable const& blue, TreeTable const& red)
   : tables_{ &blue, &red }, trees_{ tree_from(blue), tree_from(red) }, seed_{ seed } {
   rng_.state = seed != 0 ? seed : 1;
   for (Wall const& w : HALF_WALLS) {
      new_wall(EM_, w);
      new_wall(EM_, { ARENA_W - w.x - w.w, w.y, w.w, w.h });
   }
   new_wall(EM_, MIDDLE_CRATE);
   new_spot(EM_, TAG_ZONE, Shape::Zone, ZONE_POS, ZONE_SIZE, 0);
   for (std::uint8_t t{}; t < TEAMS; t += 1) {
      new_spot(EM_, TAG_BASE, Shape::Base, BASES[t], BASE_SIZE, t);
   }

   // The profiles: the seed shuffles them, the same for both teams (number k of blue
   // and number k of red get the same one), so no team has better numbers
   for (int k{}; k < PER_TEAM; k += 1) {
      auto const p{ static_cast<std::uint8_t>(rng_.below(PROFILES.size())) };
      profile_[k]            = p;
      profile_[k + PER_TEAM] = p;
   }
   for (int id{}; id < MAX_PLAYERS; id += 1) { new_player(id); }
}

//-----------------------------------------------------------------------------
// A player at its base, clean, with a new memory of the tree
//-----------------------------------------------------------------------------
void
SceneGame::new_player(int id) {
   auto const team{ static_cast<std::uint8_t>(id / PER_TEAM) };
   std::size_t const k{ static_cast<std::size_t>(id % PER_TEAM) };
   Vec2 const start{ team == 0 ? BLUE_STARTS[k] : mirror(BLUE_STARTS[k]) };
   Entity& e{ EM_.new_entity(CMP_RENDER | CMP_PHYSICS | CMP_COLLIDER | CMP_AI
                           | CMP_PLAYER) };
   e.phy.pos     = start;
   e.col         = { .size = { 2 * PLAYER_RADIUS, 2 * PLAYER_RADIUS }
                   , .kind = ColliderKind::Body };
   e.ren         = { .shape = Shape::Player, .color = team };
   e.ai.id       = static_cast<std::uint8_t>(id);
   e.ai.profile  = profile_[id];
   e.ai.traits   = PROFILES[profile_[id]];
   e.ai.facing   = { team == 0 ? 1.0f : -1.0f, 0.0f };
   e.ai.think_in = 1 + id % PER_TEAM;          // not all of them in the same tick
   e.player      = { .team = team, .health = HEALTH, .reload = 0, .manual = false };
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::update(Input const& in) {
   tick_ += 1;
   input_update(in);
   ai_update();
   physics_update();
   balls_update();
   rules_update();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Entity const*
SceneGame::player(int id) const {
   Entity const* found{ nullptr };
   EM_.for_each_matching(CMP_PLAYER, [&](Entity const& e) {
      if (e.ai.id == id) { found = &e; }
   });
   return found;
}

bool
SceneGame::over() const {
   return score_[0] >= WIN_POINTS || score_[1] >= WIN_POINTS || tick_ >= MATCH_TICKS;
}

int
SceneGame::winner() const {
   if (score_[0] == score_[1]) { return -1; }
   return score_[0] > score_[1] ? 0 : 1;
}

//-----------------------------------------------------------------------------
// Profile and rhythm: the same tree, other numbers or another rhythm
//-----------------------------------------------------------------------------
void
SceneGame::next_profile(int id) {
   profile_[id] = static_cast<std::uint8_t>((profile_[id] + 1u) % PROFILES.size());
   EM_.for_each_matching(CMP_AI, [&](Entity& e) {
      if (e.ai.id != id) { return; }
      e.ai.profile = profile_[id];
      e.ai.traits  = PROFILES[profile_[id]];
   });
}

void
SceneGame::think_slower(int id) {
   EM_.for_each_matching(CMP_AI, [&](Entity& e) {
      if (e.ai.id != id) { return; }
      std::int32_t& p{ e.ai.traits.think_every };
      p = std::min(MAX_THINK, 2 * p);
   });
}

void
SceneGame::think_faster(int id) {
   EM_.for_each_matching(CMP_AI, [&](Entity& e) {
      if (e.ai.id != id) { return; }
      std::int32_t& p{ e.ai.traits.think_every };
      p             = std::max(1, p / 2);
      e.ai.think_in = std::min(e.ai.think_in, p);
   });
}

//-----------------------------------------------------------------------------
// The first blue player decides with its tree again, from scratch: a new memory
//-----------------------------------------------------------------------------
void
SceneGame::autopilot() {
   EM_.for_each_matching(CMP_PLAYER | CMP_AI, [&](Entity& e) {
      if (e.ai.id != 0 || !e.player.manual) { return; }
      e.player.manual = false;
      e.ai.memory     = {};
      e.ai.think_in   = 1;
   });
}
