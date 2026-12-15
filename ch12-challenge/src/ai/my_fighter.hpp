#pragma once
// The profile of your fighter: the first one in luchador.txt, read with load_profiles.
// If something is wrong, the error says what (in Spanish: it is for you).
#include <expected>
#include <string>
#include <ai/agent.hpp>

[[nodiscard]] std::expected<Profile, std::string> load_my_profile(std::string const& path);
