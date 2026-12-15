#pragma once
// The helpers of the AI system that are not members of the scene (sys/ai_helpers.cpp).
//
// A fighter, every tick (SceneGame::agent_tick, sys/ai.cpp):
//   - its fatigue: the effort of the last tick, and what it does to its brain
//   - the clock of P: if it is time, it thinks: it perceives and runs its tree, and
//     what the tree decides is scheduled: it becomes its order R ticks later
//   - it acts: it does its order (act)
#include <cmp/entity.hpp>
#include <utils/vec2.hpp>

// Is a fighter at this place, and standing or not, off the stage? Then it has to come
// back: it is not on the platform, and it is outside its width or under it
[[nodiscard]] bool is_off_stage(Vec2 pos, bool grounded);
// What a fighter does with a decision (sys/ai_schedule.cpp)
void schedule(AiComponent& ai, Order const& decided);
