#pragma once
// The questions and the actions that the leaves of the trees use, by their number
// (BtNodeDesc::what). The trees are in ai/trees.hpp, the profiles in ai/profile.hpp.
#include <array>
#include <cstdint>
#include <string_view>
#include <ai/bt.hpp>

// A question about what the fighter knows: its text, and how it is answered. Inside,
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
// fighter and says how it is going: Running while it lasts, Success when done,
// Failure if it cannot
struct Action {
   using Perform = Status (*)(Context& ctx);
   constexpr Action(std::string_view t, Perform p) : text{ t }, perform_{ p } {}

   [[nodiscard]] Status run(Context& ctx) const { return perform_(ctx); }

   std::string_view text;

private:
   Perform perform_;
};

// The numbers of the questions and the actions: what a table writes in "what"
enum Ask : std::uint8_t {
   OFF_STAGE, RIVAL_OFF, IN_REACH, IN_SHOT, ITEM_HERE, HURT, TIRED, RIVAL_WEAK
};
enum Do : std::uint8_t {
   RECOVER, APPROACH, STRIKE, SHOOT, KEEP_RANGE, GO_CENTRE, TAKE_ITEM, REST, GUARD
};

extern std::array<Question, 8> const QUESTIONS;
extern std::array<Action, 9> const   ACTIONS;
