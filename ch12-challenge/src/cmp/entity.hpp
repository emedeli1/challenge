#pragma once
// The entity and its components. Like an entity of the entity_array of the Game Boy:
// every entity has room for every component, and the bits of cmp say which ones it
// really has. cmp empty: the slot is free (EntityManager::new_entity reuses it).
//
// The orbs are not entities: they live in their own pool (scn/orbs.hpp).
//
// The library (lib/libarena.a) was compiled with these structs. Do not add, remove
// or reorder their fields: your code and the library would read different bytes.
#include <cstdint>
#include <ai/agent.hpp>
#include <ai/bt.hpp>
#include <ai/humanity.hpp>
#include <cmp/cmp_mask.hpp>
#include <scn/rules.hpp>
#include <utils/box.hpp>
#include <utils/vec2.hpp>

struct PhysicsComponent {
   Vec2 pos{};              // where its centre is (every entity has one)
   Vec2 vel{};              // pixels per tick (only entities with CMP_PHYSICS move)
};

enum class Shape : std::uint8_t { Platform, Soft, Fighter, Item };

struct RenderComponent {
   Shape        shape{};
   std::uint8_t color{};    // its side: 0 blue, 1 red
};

// How it collides:
//   Solid   nothing goes through it, from any side (the main platform)
//   OneWay  it holds from above: you go up through it and land on it (the small ones)
//   Body    the solids stop it (the fighters)
//   Sensor  nothing stops it: a system checks what it touches (the items)
enum class ColliderKind : std::uint8_t { Solid, OneWay, Body, Sensor };

struct ColliderComponent {
   Vec2         size{};     // width and height of its box, centred on phy.pos
   ColliderKind kind{};

   // Its box if its centre were at pos
   [[nodiscard]] constexpr Box box_at(Vec2 pos) const {
      Vec2 half{ size * 0.5f };
      return { pos - half, pos + half };
   }
};

// It decides with a behaviour tree. The tree is not here: it is shared (SceneGame has
// one per fighter, built from its table). What is here belongs to THIS fighter: what it
// knows, its numbers, its fatigue, its memory of the tree and what it has to do
struct AiComponent {
   std::uint8_t  id{};             // its number: 0 blue, 1 red
   Profile       base{};           // who it is: its profile with its level and its variation
   Profile       traits{};         // what it uses now: base, with its fatigue on
   std::int32_t  fatigue{};        // 0 to 1000 (humanity.hpp): the brain gets slower with it

   // How it thinks: once every P ticks it perceives and runs its tree. What the tree
   // says does not become its order until R ticks later: it reacts late
   std::int32_t  think_in{ 1 };    // ticks until it thinks again (P: traits.think_every)
   Percept       seen{};           // what it perceived the last time it thought
   Order         order{};          // what it does now
   Order         pending{};        // what it has decided, and will do in react_in ticks
   std::int32_t  react_in{};       // > 0: ticks until pending becomes the order (R)
   BtMemory      memory{};         // what it remembers of the tree: one number per node
   BtTrace       last{};           // how its last run went (the HUD draws it)
   Status        result{};         // what the root answered
};

// It fights: its damage, its moves and what it is doing with its body
struct FighterComponent {
   std::uint8_t side{};            // 0 blue (on the left), 1 red
   std::int32_t damage{};          // % : the more it has, the further a hit sends it
   std::int32_t stun{};            // > 0: sent flying, it cannot do anything
   std::int32_t strike{};          // > 0: ticks left of its strike (it is committed)
   std::int32_t shooting{};        // > 0: ticks left of its shot
   std::int32_t cooldown{};        // ticks until it can strike again
   std::int32_t shot_cooldown{};   // ticks until it can shoot again
   std::int32_t shield{};          // > 0: it was just back, nobody can hurt it
   std::int32_t jumps{ MAX_JUMPS };   // jumps it has left (back on the ground: all)
   std::int32_t face{ 1 };         // -1 looks left, +1 looks right
   bool         grounded{};        // it stands on something
   bool         hit_done{};        // its strike already touched (once per strike)
   bool         manual{};          // the player moves it (the keys)
   Effort       effort{};          // the most tiring thing it did this tick
};

// The heal item: it lasts a while
struct ItemComponent {
   std::int32_t ticks{};
};

struct Entity {
   CmpMask           cmp{};        // which components it has. Empty: free slot
   PhysicsComponent  phy{};
   RenderComponent   ren{};
   ColliderComponent col{};
   AiComponent       ai{};
   FighterComponent  fighter{};
   ItemComponent     item{};
};
