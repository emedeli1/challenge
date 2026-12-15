#pragma once
// What a fighter decides with, and what it decides: what it knows of the game when it
// thinks (Percept), who it is (Profile) and what it does until it thinks again (Order).
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <utils/vec2.hpp>

// The options a fighter chooses between by utility (ai/utility.hpp). A profile has a
// weight for each: how much that fighter likes it
enum class Opt : std::uint8_t { Fight, Zone, Centre, Heal, Rest };
inline constexpr std::size_t N_OPTIONS{ 5 };

//-----------------------------------------------------------------------------
// A name that OWNS its letters: an array and a size, like Children. A std::string_view
// only LOOKS at letters that live somewhere else. If those letters are in a line that
// has been read, and the line is read again, the view looks at other letters, or at
// nothing at all: it dangles. A Name copies them: it can go wherever the profile goes
//-----------------------------------------------------------------------------
struct Name {
   static constexpr std::size_t CAPACITY{ 15 };

   constexpr Name() = default;
   // It fails (false) if the text does not fit: a name is never cut in half
   [[nodiscard]] constexpr bool assign(std::string_view text) {
      if (text.size() > CAPACITY) { return false; }
      for (std::size_t i{}; i < text.size(); i += 1) { chars_[i] = text[i]; }
      size_ = static_cast<std::uint8_t>(text.size());
      return true;
   }
   [[nodiscard]] constexpr std::string_view view() const { return { chars_.data(), size_ }; }

private:
   std::array<char, CAPACITY> chars_{};
   std::uint8_t               size_{};
};

//-----------------------------------------------------------------------------
// The numbers of a fighter: the same tree, other numbers. They come from a text
// (profiles.txt), a CPU level changes them (ai/profile_level.cpp) and the seed varies
// them a little (ai/profile_vary.cpp)
//-----------------------------------------------------------------------------
struct Profile {
   Name                                  name{};
   float                                 walk{ 2.0f };   // pixels per tick
   std::int32_t                          think_every{ 6 };   // P: ticks between two thoughts
   std::int32_t                          react{ 8 };         // R: ticks from deciding to doing
   std::array<std::int32_t, N_OPTIONS>   weight{ 100, 100, 100, 100, 100 };   // in %
};

//-----------------------------------------------------------------------------
// What a fighter knows when it thinks: a snapshot, filled in by the game
// (sys/ai_perceive.cpp). The tree only looks at this: never at the game itself.
// Distances in pixels, damage in %, the rest from 0 to 100
//-----------------------------------------------------------------------------
struct Percept {
   Vec2         me{};
   bool         grounded{};          // it stands on something
   std::int32_t jumps{};             // jumps it has left
   bool         off_stage{};         // it is off the stage: it has to come back
   bool         melee_ready{};       // it can strike now
   bool         shot_ready{};        // it can shoot now
   std::int32_t damage{};            // its damage, in %
   std::int32_t stocks{};
   std::int32_t fatigue{};           // 0 (fresh) to 100 (exhausted)
   std::int32_t confidence{};        // 0 (afraid) to 100 (sure): its mood
   std::int32_t edge{};              // pixels from it to the nearest edge of the stage

   bool         rival_here{};        // the rival is in the game (not waiting to come back)
   Vec2         rival{};
   std::int32_t dx{};                // rival minus me, in pixels (> 0: it is to my right)
   std::int32_t dy{};                //   (> 0: it is below me)
   std::int32_t dist{ 9999 };        // pixels from me to the rival (9999: it is not here)
   std::int32_t rival_damage{};
   std::int32_t rival_stocks{};
   std::int32_t rival_edge{};        // the same for the rival (9999: it is not here)
   bool         rival_off_stage{};

   bool         item_here{};         // a heal item is on the stage
   Vec2         item{};
   std::int32_t item_dist{};         // pixels to it (9999 if there is none)
};

//-----------------------------------------------------------------------------
// What the tree says the fighter has to do. It goes on doing it, every tick, until it
// thinks again and the reaction time passes: the AI system does it (sys/ai_act.cpp)
//-----------------------------------------------------------------------------
struct Order {
   std::string_view doing{};      // what it is doing: the text of the leaf (the HUD)
   bool             move{};       // it walks to x = to (and stops there)
   float            to{};
   std::int32_t     face{};       // -1 left, +1 right, 0: where it walks
   bool             jump{};       // ONE jump, as soon as it can
   bool             strike{};     // ONE strike, as soon as it can
   bool             shoot{};      // ONE shot, as soon as it can
};
