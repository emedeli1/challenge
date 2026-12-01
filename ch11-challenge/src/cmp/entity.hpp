#pragma once
// The entity and its components. Like an entity of the entity_array of the Game Boy:
// every entity has room for every component, and the bits of cmp say which ones it
// really has. cmp empty: the slot is free (EntityManager::new_entity reuses it).
//
// The paint balls are not entities: they live in their own pool (scn/balls.hpp).
//
// The library (lib/libarena.a) was compiled with these structs. Do not add, remove
// or reorder their fields: your code and the library would read different bytes.
#include <cstdint>
#include <ai/agent.hpp>
#include <ai/bt.hpp>
#include <cmp/cmp_mask.hpp>
#include <utils/box.hpp>
#include <utils/vec2.hpp>

struct PhysicsComponent {
   Vec2 pos{};              // where its centre is (every entity has one)
   Vec2 vel{};              // pixels per tick (only entities with CMP_PHYSICS move)
   Vec2 slide{};            // a body blocked by a solid: which way it slides along it
};

enum class Shape : std::uint8_t { Wall, Player, Zone, Base };

struct RenderComponent {
   Shape        shape{};
   std::uint8_t color{};    // its team: 0 blue, 1 red
};

// How it collides:
//   Solid   nothing goes through it (the walls)
//   Body    the solids stop it (the players)
//   Sensor  nothing stops it: a system checks what it touches (the zone, the bases)
enum class ColliderKind : std::uint8_t { Solid, Body, Sensor };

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
// one per team). What is here belongs to THIS player: what it knows, its numbers, its
// memory of the tree and what it has to do
struct AiComponent {
   std::uint8_t  id{};             // its number: 0-3 blue, 4-7 red
   std::uint8_t  profile{};        // index of the table of profiles
   Profile       traits{};         // its numbers: a copy of its profile
   Vec2          facing{ 1, 0 };   // where it looks

   // How it thinks: once every P ticks it perceives and runs its tree. Between two
   // thoughts it goes on doing its order
   std::int32_t  think_in{ 1 };    // ticks until it thinks again (P: traits.think_every)
   Percept       seen{};           // what it perceived the last time it thought
   Order         order{};          // what it does until it thinks again
   BtMemory      memory{};         // what it remembers of the tree: one number per node
   BtTrace       last{};           // how its last run went (the HUD draws it)
   Status        result{};         // what the root answered
};

// It plays: a team, its paint and its gun
struct PlayerComponent {
   std::uint8_t team{};            // 0 blue, 1 red
   std::int32_t health{ 2 };       // 2: clean; 1: one hit; 0: out
   std::int32_t reload{};          // ticks until it can shoot again
   bool         manual{};          // the player moves it (the keys)
};

struct Entity {
   CmpMask           cmp{};        // which components it has. Empty: free slot
   PhysicsComponent  phy{};
   RenderComponent   ren{};
   ColliderComponent col{};
   AiComponent       ai{};
   PlayerComponent   player{};
};
