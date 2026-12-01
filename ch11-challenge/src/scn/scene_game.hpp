#pragma once
// The game scene: the entities, the balls, the trees of the two teams, their
// blackboards, the seed and the systems.
// Each system is a member function of the scene, implemented in its own file of src/sys/
// (sys/ai.cpp implements ai_update, and so on), like the sys_*.asm files of the Game
// Boy. Most of them are compiled inside the library (lib/libarena.a). The library was
// compiled with this class: do not change its data members.
#include <array>
#include <cstdint>
#include <ai/bt.hpp>
#include <ai/squad.hpp>
#include <ai/trees.hpp>
#include <man/man_entity.hpp>
#include <scn/balls.hpp>
#include <scn/rules.hpp>
#include <utils/rng.hpp>

// The canvas: render always draws at this size, and main scales it to the window
inline constexpr int SCREEN_W{ 1920 };
inline constexpr int SCREEN_H{ 1080 };

// What the player does this tick (main reads it from the keyboard): it moves the first
// blue player (number 1 in the HUD)
struct Input {
   Vec2 dir{};            // where it walks ({0, 0}: it stays)
   bool shoot{};          // it shoots at the nearest rival it sees
};

// What the player is looking at. It is not part of the game: the systems never change it
struct Ui {
   int  selected{ 0 };    // the player whose tree the HUD shows
   bool paused{ false };
   bool step_once{ false };
   bool whole{ false };   // the HUD shows the whole tree (key F): if not, folded
};

struct SceneGame {
   // A match: the seed, and the table of the tree of each team
   [[nodiscard]] SceneGame(std::uint32_t seed, TreeTable const& blue
                         , TreeTable const& red);

   void update(Input const& in);           // one tick: every system, in the same order
   void render(Ui const& ui) const;        // render system (src/sys/render.cpp)

   // To experiment from the keyboard (they change the player with that number)
   void next_profile(int id);              // the next profile of the table
   void think_slower(int id);              // it thinks half as often
   void think_faster(int id);              // it thinks twice as often
   void autopilot();                       // blue player 1 decides by itself again

   [[nodiscard]] EntityManager const& entities() const { return EM_; }
   [[nodiscard]] BallPool const&      balls()    const { return balls_; }
   [[nodiscard]] BehaviourTree const& tree(int team) const { return trees_[team]; }
   [[nodiscard]] TreeTable const&     table(int team) const { return *tables_[team]; }
   [[nodiscard]] Blackboard const&    squad(int team) const { return squads_[team]; }
   [[nodiscard]] int                  score(int team) const { return score_[team]; }
   [[nodiscard]] std::int32_t         respawn_in(int id) const { return respawn_[id]; }
   [[nodiscard]] std::uint32_t        tick()  const { return tick_; }
   [[nodiscard]] std::uint32_t        seed()  const { return seed_; }
   [[nodiscard]] int                  holder() const { return holder_; }
   // The player with that number, or nullptr while it is out
   [[nodiscard]] Entity const*        player(int id) const;
   // The match is over: a team has WIN_POINTS, or the time is over
   [[nodiscard]] bool                 over() const;
   // Who wins: 0 blue, 1 red, -1 a draw (so far)
   [[nodiscard]] int                  winner() const;

   // What can be seen (src/sys/ai_sight.cpp). They only read: the HUD uses them too
   [[nodiscard]] bool line_of_sight(Vec2 from, Vec2 to) const;
   [[nodiscard]] bool solid_at(Box const& box) const;

   // The parts of the AI system, each one in its own file of src/sys/ (ai_*.cpp)
   void agent_tick(Entity& e);                    // one player, one tick
   void think(Entity& e);                         // perceive and run its tree
   void perceive(Entity& e);                      // its Percept
   // The part of its Percept that comes from its squad (sys/ai_perceive_squad.cpp)
   void perceive_squad(Entity const& e, Percept& p) const;
   [[nodiscard]] bool sees(Entity const& e, Vec2 target) const;
   void act(Entity& e);                           // what it does with its order
   void shoot(Entity& e, Vec2 aim);               // a ball from it towards aim
   // The pulse of the aim (sys/ai_sway.cpp): the width of its sway, in degrees to each
   // side (what the state of the player says), and the degrees it is off right now
   // (where the clock puts it inside that width)
   [[nodiscard]] int sway_width(Entity const& e) const;
   [[nodiscard]] int sway(Entity const& e) const;
   // A player is painted: one hit less, and out if it has no more (sys/rules.cpp)
   void paint(Entity& e);

private:
   friend struct Probe;                    // the tests of the exercises look inside

   // The systems, in the order update() calls them. Each one in src/sys/
   void input_update(Input const& in);     // input.cpp     the keys: first blue player
   void ai_update();                       // ai.cpp        every player: agent_tick
   void physics_update();                  // physics.cpp   the players move
   void balls_update();                    // balls.cpp     the balls fly and paint:
   void balls_fly();                       //   balls_fly.cpp   they fly, they fall
   void balls_hit();                       //   balls_hit.cpp   they paint every rival
                                           //                   they touch
   void rules_update();                    // rules.cpp     the zone, the points, back in

   // A player of a team, with its number, at its base (scene_game.cpp)
   void new_player(int id);

   EntityManager                    EM_{ MAX_ENTITIES };
   BallPool                         balls_{};
   std::array<TreeTable const*, TEAMS> tables_{};
   std::array<BehaviourTree, TEAMS>    trees_{};     // ONE tree per team: shared
   std::array<Blackboard, TEAMS>       squads_{};    // what each team knows together
   std::array<int, TEAMS>              score_{};
   std::array<std::int32_t, MAX_PLAYERS> respawn_{}; // > 0: ticks until it is back
   std::array<std::uint8_t, MAX_PLAYERS> profile_{}; // the profile of each number
   Xorshift32    rng_{};
   std::uint32_t tick_{};
   std::uint32_t seed_{};
   int           turn_{};                  // the player that goes first this tick
   int           holder_{ -1 };            // the team alone in the zone (-1: nobody)
};
