#pragma once
// The profiles: who each fighter is. They are DATA, a text with one line per profile
// (profiles.txt), not code:
//
//     # name      walk  P  R   fight zone centre heal rest
//     Rápido      2.5   5  8   130   50   30      90   70
//
// From the text to the numbers there are three steps, and each one can go wrong:
//   - read the line into a Profile (parse_profile): it can have too few fields, a word
//     where a number goes, or a number out of its range
//   - the CPU level (apply_level, ai/humanity.hpp) makes it a beginner or an expert
//   - the seed varies it a little (vary): the same style, never two identical fighters
#include <array>
#include <charconv>
#include <cstdint>
#include <expected>
#include <string_view>
#include <vector>
#include <ai/agent.hpp>

enum class ParseProblem : std::uint8_t {
   TooFewFields, TooManyFields, BadNumber, OutOfRange, NameTooLong
};
inline constexpr std::array<std::string_view, 5> PARSE_PROBLEM_NAME {
     "faltan campos", "sobran campos", "un campo que no es un número"
   , "un número fuera de su rango", "un nombre demasiado largo"
};
struct ParseError {
   ParseProblem problem{};
   std::size_t  line{};        // the number of the line in the text (the first is 1)

   [[nodiscard]] bool operator==(ParseError const&) const = default;
};

// The fields of a line, separated by spaces, tabs or commas: views of the SAME line (a
// view does not copy: it dies with the text it looks at)
inline constexpr std::size_t MAX_FIELDS{ 12 };
struct Fields {
   std::array<std::string_view, MAX_FIELDS> of{};
   std::size_t                              count{};
};
// A separator between two fields: a space, a tab or a comma
[[nodiscard]] constexpr bool is_sep(char c) { return c == ' ' || c == '\t' || c == ','; }

[[nodiscard]] Fields split_fields(std::string_view line);      // ai/profile_fields.cpp

// A number in a field: the WHOLE field must be the number, and it must be in [low, high]
// (std::from_chars reads it: it says where it stopped and if it could). It is already
// written: parse_profile uses it for each of its numbers
template <class T>
[[nodiscard]] std::expected<T, ParseProblem> number(std::string_view field, T low, T high) {
   T value{};
   auto const [end, error]{ std::from_chars(field.data(), field.data() + field.size(), value) };
   if (error != std::errc{} || end != field.data() + field.size()) {
      return std::unexpected{ ParseProblem::BadNumber };
   }
   if (value < low || value > high) { return std::unexpected{ ParseProblem::OutOfRange }; }
   return value;
}

// One line: a profile, or what is wrong with it: first the number of fields, then the
// numbers in order, and the name last (ai/profile_parse.cpp)
[[nodiscard]] std::expected<Profile, ParseProblem> parse_profile(std::string_view line);

// A whole text: its profiles, or the first line that is wrong. Empty lines and lines
// that start with # are skipped (ai/profile_load.cpp)
[[nodiscard]] std::expected<std::vector<Profile>, ParseError>
load_profiles(std::string_view text);

// The profile that a seed makes of another: the speed scaled by 90% to 110%, then each
// weight by 80% to 120%, and R one tick less, the same or one more. The numbers come from
// Xorshift32 started from the seed and the fighter's number, so the same seed, the same
// fighter (ai/profile_vary.cpp)
[[nodiscard]] Profile vary(Profile const& base, std::uint32_t seed, std::int32_t id);

// The profiles of the game: the text profiles.txt, built into the program, read once
extern std::string_view const PROFILES_TEXT;
[[nodiscard]] std::vector<Profile> const& profiles();
