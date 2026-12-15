#include "scene_game.hpp"
#include <algorithm>
#include <cstdio>
#include <exception>
#include <print>
#include "level.hpp"

// The most entities alive at once must fit in the manager: the platforms, the two
// fighters and an item
static_assert(1 + SOFT_STAGE.size() + SIDES + 1 <= MAX_ENTITIES);

namespace {

void new_platform(EntityManager& EM, Platform const& w, ColliderKind kind, Shape shape) {
   Entity& e{ EM.new_entity(CMP_RENDER | CMP_COLLIDER) };
   e.phy.pos = { w.x + w.w / 2, w.y + w.h / 2 };
   e.col     = { .size = { w.w, w.h }, .kind = kind };
   e.ren     = { .shape = shape, .color = 0 };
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
// The stage is made of entities too. The two trees are built once, from their tables.
// Each side gets its profile: its level makes it a beginner or an expert, and the seed
// varies it a little (the two sides differently): the only things the seed decides, with
// when the items come
//-----------------------------------------------------------------------------
SceneGame::SceneGame(std::uint32_t seed, Brain const& blue, Brain const& red)
   : tables_{ blue.tree, red.tree }, trees_{ tree_from(*blue.tree), tree_from(*red.tree) }
   , levels_{ blue.level, red.level }, stocks_{ STOCKS, STOCKS }
   , plan_{ make_item_plan(seed) }, seed_{ seed } {
   new_platform(EM_, MAIN_STAGE, ColliderKind::Solid, Shape::Platform);
   for (Platform const& w : SOFT_STAGE) {
      new_platform(EM_, w, ColliderKind::OneWay, Shape::Soft);
   }
   std::array<Brain const*, SIDES> const brains{ &blue, &red };
   for (int side{}; side < SIDES; side += 1) {
      Brain const& b{ *brains[static_cast<std::size_t>(side)] };
      profiles_[static_cast<std::size_t>(side)]
         = vary(apply_level(b.profile, b.level), seed, side);
      new_fighter(side, STARTS[static_cast<std::size_t>(side)], 0);
   }
}

//-----------------------------------------------------------------------------
// A fighter of a side, clean, with a new memory of the tree. Its shield: ticks in which
// nothing hurts it
//-----------------------------------------------------------------------------
void
SceneGame::new_fighter(int side, Vec2 at, std::int32_t shield) {
   auto const s{ static_cast<std::size_t>(side) };
   Entity& e{ EM_.new_entity(CMP_RENDER | CMP_PHYSICS | CMP_COLLIDER | CMP_AI
                           | CMP_FIGHTER) };
   e.phy.pos     = at;
   e.col         = { .size = { FIGHTER_W, FIGHTER_H }, .kind = ColliderKind::Body };
   e.ren         = { .shape = Shape::Fighter, .color = static_cast<std::uint8_t>(side) };
   e.ai.id       = static_cast<std::uint8_t>(side);
   e.ai.base     = profiles_[s];
   e.ai.traits   = profiles_[s];
   // Not both in the same tick, and not always the same one first: the seed says who
   e.ai.think_in = 1 + static_cast<std::int32_t>((seed_ + static_cast<std::uint32_t>(side)) % 2);
   e.fighter.side   = static_cast<std::uint8_t>(side);
   e.fighter.face   = side == 0 ? 1 : -1;
   e.fighter.shield = shield;
}

void
SceneGame::new_item(std::size_t spot) {
   Entity& e{ EM_.new_entity(CMP_RENDER | CMP_COLLIDER | CMP_ITEM) };
   e.phy.pos     = ITEM_SPOTS[spot];
   e.col         = { .size = { ITEM_SIZE, ITEM_SIZE }, .kind = ColliderKind::Sensor };
   e.ren         = { .shape = Shape::Item, .color = 0 };
   e.item.ticks  = ITEM_TICKS;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void
SceneGame::update(Keys const& keys) {
   tick_ += 1;
   input_update(keys);
   ai_update();
   fighters_update();
   physics_update();
   orbs_update();
   rules_update();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Entity const*
SceneGame::fighter(int side) const {
   Entity const* found{ nullptr };
   EM_.for_each_matching(CMP_FIGHTER, [&](Entity const& e) {
      if (e.fighter.side == side) { found = &e; }
   });
   return found;
}

Entity const*
SceneGame::item() const {
   return EM_.first_matching(CMP_ITEM);
}

bool
SceneGame::over() const {
   return stocks_[0] == 0 || stocks_[1] == 0 || tick_ >= MATCH_TICKS;
}

// More stocks wins. A tie: the one with less damage (a fighter that is out has none).
// A tie again: nobody
int
SceneGame::winner() const {
   if (stocks_[0] != stocks_[1]) { return stocks_[0] > stocks_[1] ? 0 : 1; }
   auto damage = [&](int side) {
      Entity const* e{ fighter(side) };
      return e ? e->fighter.damage : 0;
   };
   if (damage(0) == damage(1)) { return -1; }
   return damage(0) < damage(1) ? 0 : 1;
}

//-----------------------------------------------------------------------------
// To experiment: the level and the rhythm of a fighter
//-----------------------------------------------------------------------------
void
SceneGame::next_level(int side) {
   auto const s{ static_cast<std::size_t>(side) };
   std::int32_t const was{ levels_[s] };
   levels_[s] = was >= MAX_LEVEL ? MIN_LEVEL : was + 1;
   // The same fighter, played at another level: its profile as it was, with the new one
   Profile base{ profiles_[s] };
   base.think_every -= LEVELS[static_cast<std::size_t>(was - 1)].think_add;
   base.react       -= LEVELS[static_cast<std::size_t>(was - 1)].react_add;
   base.walk         = base.walk * 100.0f
                     / static_cast<float>(LEVELS[static_cast<std::size_t>(was - 1)].walk_pct);
   profiles_[s] = apply_level(base, levels_[s]);
   EM_.for_each_matching(CMP_AI, [&](Entity& e) {
      if (e.ai.id != side) { return; }
      e.ai.base   = profiles_[s];
      e.ai.traits = tired(e.ai.base, e.ai.fatigue / 100);
   });
}

void
SceneGame::think_slower(int side) {
   EM_.for_each_matching(CMP_AI, [&](Entity& e) {
      if (e.ai.id != side) { return; }
      e.ai.base.think_every = std::min(MAX_THINK, 2 * e.ai.base.think_every);
   });
}

void
SceneGame::think_faster(int side) {
   EM_.for_each_matching(CMP_AI, [&](Entity& e) {
      if (e.ai.id != side) { return; }
      e.ai.base.think_every = std::max(1, e.ai.base.think_every / 2);
      e.ai.think_in         = std::min(e.ai.think_in, e.ai.base.think_every);
   });
}

//-----------------------------------------------------------------------------
// The blue fighter decides with its tree again, from scratch: a new memory
//-----------------------------------------------------------------------------
void
SceneGame::autopilot() {
   EM_.for_each_matching(CMP_FIGHTER | CMP_AI, [&](Entity& e) {
      if (e.ai.id != 0 || !e.fighter.manual) { return; }
      e.fighter.manual = false;
      e.ai.memory      = {};
      e.ai.react_in    = 0;
      e.ai.think_in    = 1;
   });
}
