#pragma once
// The players: their profiles, and the questions and actions that the leaves of the
// trees use, by their number (BtNodeDesc::what). The trees are in ai/trees.hpp.
#include <array>
#include <cstdint>
#include <string_view>
#include <ai/bt.hpp>

// A question about what the player knows: its text, and how it is answered. Inside,
// a pointer to the function (a lambda); from outside, holds()
struct Question {
   using Answer = bool (*)(Percept const& p);
   constexpr Question(std::string_view t, Answer a) : text{ t }, answer_{ a } {}

   [[nodiscard]] bool holds(Percept const& p) const { return answer_(p); }

   std::string_view text;

private:
   Answer answer_;
};

// An action: its text, and what it does when it runs. It writes the order of the
// player and says how it is going: Running on its way, Success when done, Failure if
// it cannot
struct Action {
   using Perform = Status (*)(Context& ctx);
   constexpr Action(std::string_view t, Perform p) : text{ t }, perform_{ p } {}

   [[nodiscard]] Status run(Context& ctx) const { return perform_(ctx); }

   std::string_view text;

private:
   Perform perform_;
};

// The numbers of the questions and the actions: what a table writes in "what"
enum Ask : std::uint8_t { SEES_RIVAL, MARKED, SQUAD_KNOWS };
enum Do : std::uint8_t {
   GO_TO_SPOT, GUARD_ZONE, STRAFE, SHOOT, STOP, GO_TO_ALERT
};

extern std::array<Question, 3> const QUESTIONS;
extern std::array<Action, 6> const   ACTIONS;
extern std::array<Profile, 3> const  PROFILES;
