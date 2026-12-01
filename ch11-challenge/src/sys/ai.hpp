#pragma once
// The helpers of the AI system that are not members of the scene (sys/ai_helpers.cpp).
//
// A player, every tick (SceneGame::agent_tick, sys/ai.cpp):
//   - the clock of P: if it is time, it thinks: it perceives and runs the tree of its
//     team, which leaves it an order
//   - it acts: it does its order (act)
#include <cmp/entity.hpp>
#include <utils/vec2.hpp>

// Walk towards target at that speed, looking that way (it slows down when it is about
// to arrive). A target by the edge of the field is moved to where its body fits
void go_to(Entity& e, Vec2 target, float speed);
// The same vector, turned that many radians
[[nodiscard]] Vec2 turned(Vec2 v, float radians);
// Whole pixels from a to b
[[nodiscard]] int pixels(Vec2 a, Vec2 b);
// The cosine of half the cone of vision: a direction is inside the cone if the
// cosine of its angle with facing is at least this
[[nodiscard]] float half_cone_cos(int cone_degrees);
// Do the boxes of a and b overlap?
[[nodiscard]] bool touch(Entity const& a, Entity const& b);
