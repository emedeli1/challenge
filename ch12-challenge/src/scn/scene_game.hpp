#pragma once
// The game scene: the entities, the orbs, the trees of the two fighters, the seed and
// the systems.
// Each system is a member function of the scene, implemented in its own file of src/sys/
// (sys/ai.cpp implements ai_update, and so on), like the sys_*.asm files of the Game
// Boy. Most of them are compiled inside the library (lib/libarena.a). The library was
// compiled with this class: do not change its data members.
#include <array>
#include <cstdint>
#include <vector>
#include <ai/bt.hpp>
#include <ai/humanity.hpp>
#include <ai/profile.hpp>
#include <ai/trees.hpp>
#include <man/man_entity.hpp>
#include <scn/item_plan.hpp>
#include <scn/orbs.hpp>
#include <scn/rules.hpp>
#include <utils/rng.hpp>

// The canvas: render always draws at this size, and main scales it to the window
inline constexpr int SCREEN_W{ 1920 };
inline constexpr int SCREEN_H{ 1080 };

// Who a fighter is: how it decides (its tree), its numbers (its profile) and how well
// it plays (its CPU level, from 1 to 9)
struct Brain {
   TreeTable const* tree{ &UTILITY_TREE };
   Profile          profile{};
   std::int32_t     level{ MAX_LEVEL };
};

// What the keys say this tick (main reads them): they move the blue fighter
struct Keys {
   std::int32_t dir{};      // -1 left, +1 right, 0: none
   bool         jump{};
   bool         strike{};
   bool         shoot{};
};

// What the person is looking at. It is not part of the game: the systems never change it
struct Ui {
   int  selected{ 0 };      // the fighter whose tree the HUD shows
   bool paused{ false };
   bool step_once{ false };
   bool whole{ false };     // the HUD shows the whole tree (key F): if not, folded
};

struct SceneGame {
   // A match: the seed, and who plays each side. The seed varies the profiles a little and
   // decides when the items come (it is the only thing it decides)
   [[nodiscard]] SceneGame(std::uint32_t seed, Brain const& blue, Brain const& red);

   void update(Keys const& keys);          // one tick: every system, in the same order
   void render(Ui const& ui) const;        // render system (src/sys/render.cpp)

   // To experiment from the keyboard (they change the fighter of that side)
   void next_level(int side);              // the next CPU level (it wraps from 9 to 1)
   void think_slower(int side);            // it thinks half as often
   void think_faster(int side);            // it thinks twice as often
   void autopilot();                       // the blue fighter decides by itself again

   [[nodiscard]] EntityManager const& entities() const { return EM_; }
   [[nodiscard]] OrbPool const&       orbs()     const { return orbs_; }
   [[nodiscard]] BehaviourTree const& tree(int side) const { return trees_[side]; }
   [[nodiscard]] TreeTable const&     table(int side) const { return *tables_[side]; }
   [[nodiscard]] int                  stocks(int side) const { return stocks_[side]; }
   [[nodiscard]] std::int32_t         respawn_in(int side) const { return respawn_[side]; }
   [[nodiscard]] std::int32_t         level(int side) const { return levels_[side]; }
   [[nodiscard]] std::uint32_t        tick()  const { return tick_; }
   [[nodiscard]] std::uint32_t        seed()  const { return seed_; }
   // The fighter of that side, or nullptr while it is out
   [[nodiscard]] Entity const*        fighter(int side) const;
   // The heal item, or nullptr if there is none
   [[nodiscard]] Entity const*        item() const;
   // The match is over: a side has no stocks left, or the time is over
   [[nodiscard]] bool                 over() const;
   // Who wins: 0 blue, 1 red, -1 a draw (so far)
   [[nodiscard]] int                  winner() const;

   // What can be seen and touched (src/sys/physics_helpers.cpp)
   [[nodiscard]] bool solid_at(Box const& box) const;

   // The parts of the AI system, each one in its own file of src/sys/ (ai_*.cpp)
   void agent_tick(Entity& e);                    // one fighter, one tick
   void think(Entity& e);                         // perceive and run its tree
   void perceive(Entity& e);                      // its Percept
   void act(Entity& e);                           // what it does with its order
   // A fighter is hit: its damage grows and it is sent flying (sys/fighters_hit.cpp)
   void hit(Entity& victim, std::int32_t from, std::int32_t damage, float kb_base
          , float kb_grow);

private:
   friend struct Probe;                    // the tests of the exercises look inside

   // The systems, in the order update() calls them. Each one in src/
   void input_update(Keys const& keys);    // input.cpp     the keys: the blue fighter
   void ai_update();                       // ai.cpp        every fighter: agent_tick
   void fighters_update();                 // fighters.cpp  strikes, shots, timers
   void physics_update();                  // physics.cpp   gravity, walking, landing
   void orbs_update();                     // orbs.cpp      the orbs fly and hurt:
   void orbs_fly();                        //   orbs_fly.cpp
   void orbs_hit();                        //   orbs_hit.cpp
   void rules_update();                    // rules.cpp     knock outs, back in, items

   // A fighter of a side, at a place (scene_game.cpp), and an item at a spot
   void new_fighter(int side, Vec2 at, std::int32_t shield);
   void new_item(std::size_t spot);
   void fighter_tick(Entity& e);           // fighters.cpp  one fighter
   void strike_hit(Entity& attacker);      // fighters.cpp  (the hit box of a strike)
   void spawn_orb(Entity const& shooter);  // fighters.cpp

   EntityManager                       EM_{ MAX_ENTITIES };
   OrbPool                             orbs_{};
   std::array<TreeTable const*, SIDES> tables_{};
   std::array<BehaviourTree, SIDES>    trees_{};     // ONE tree per fighter
   std::array<Profile, SIDES>          profiles_{};  // who each side is, as the match began
   std::array<std::int32_t, SIDES>     levels_{};
   std::array<int, SIDES>              stocks_{};
   std::array<std::int32_t, SIDES>     respawn_{};   // > 0: ticks until it is back
   std::array<ItemPlan, PLANNED_ITEMS> plan_{};      // the items of this seed
   std::size_t                         next_item_{};
   std::uint32_t tick_{};
   std::uint32_t seed_{};
   int           turn_{};                  // the fighter that goes first this tick
};
