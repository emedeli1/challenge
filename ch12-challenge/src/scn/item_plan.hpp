#pragma once
// The environment of a match, decided by its seed BEFORE it starts: when the heal items
// appear, and where. During the match nothing is left to chance: the same seed, the
// same plan, the same match.
#include <array>
#include <cstdint>
#include <scn/level.hpp>
#include <scn/rules.hpp>

struct ItemPlan {
   std::uint32_t tick{};       // when it appears
   std::uint8_t  spot{};       // where: a place of ITEM_SPOTS
};

inline constexpr std::size_t PLANNED_ITEMS{ 6 };

// The plan of a seed (scn/item_plan.cpp)
[[nodiscard]] std::array<ItemPlan, PLANNED_ITEMS> make_item_plan(std::uint32_t seed);
