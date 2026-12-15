#pragma once
// What every test of the exercises uses: how a test says what it checks, and a few things
// to make small trees (Rig, the rows OK, RUN...).
// Do not change these files: they are the tests.
//
// Every exercise has two tests:
//   P1  what usually happens
//   P2  the limits: the smallest, the largest, the equal, none at all...
#include <array>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <format>
#include <optional>
#include <print>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include <unistd.h>
#include <ai/humanity.hpp>
#include <ai/players.hpp>
#include <ai/profile.hpp>
#include <ai/trees.hpp>
#include <ai/utility.hpp>
#include <scn/scene_game.hpp>
#include <sys/ai.hpp>
#include <utils/rng.hpp>

// How a value is shown in a message
inline std::string show(bool b)               { return b ? "sí" : "no"; }
inline std::string show(int n)                { return std::to_string(n); }
inline std::string show(std::size_t n)        { return n == NONE ? "ninguna (NONE)" : std::to_string(n); }
inline std::string show(std::uint32_t n)      { return std::to_string(n); }
inline std::string show(std::uint8_t n)       { return std::to_string(n); }
inline std::string show(float f)              { return std::format("{:.2f}", f); }
inline std::string show(std::string const& s) { return "«" + s + "»"; }
inline std::string show(std::string_view s)   { return "«" + std::string{ s } + "»"; }
inline std::string show(Status s) {
   return std::string{ STATUS_NAME[std::to_underlying(s)] };
}
inline std::string show(ParseProblem p) {
   return std::string{ PARSE_PROBLEM_NAME[std::to_underlying(p)] };
}
inline std::string show(ParseError const& e) {
   return std::format("{} (línea {})", show(e.problem), e.line);
}
inline std::string show(std::vector<ParseError> const& v) {
   if (v.empty()) { return "ninguno"; }
   std::string out;
   for (ParseError const& e : v) { out += (out.empty() ? "" : "; ") + show(e); }
   return out;
}
inline std::string show(std::vector<std::string> const& v) {
   std::string out;
   for (std::string const& s : v) { out += (out.empty() ? "" : ", ") + s; }
   return "[" + out + "]";
}
inline std::string show(std::vector<int> const& v) {
   std::string out;
   for (int n : v) { out += (out.empty() ? "" : ", ") + std::to_string(n); }
   return "[" + out + "]";
}

inline bool near(float a, float b) { return std::abs(a - b) < 0.001f; }

// The tests of one exercise. It prints each check and, at the end, P1 and P2
struct Prueba {
   explicit Prueba(std::string_view title) {
      std::println("\n== {}", title);
      current = this;
      // If your code stops the program (a value that is not there, a division by zero,
      // a loop that never ends), say where, instead of stopping without a word
      for (int s : { SIGABRT, SIGSEGV, SIGFPE, SIGALRM }) { std::signal(s, stopped); }
      alarm(10);
   }
   Prueba(Prueba const&) = delete;
   // A test that did not get to run (the program stopped before) is not passed
   ~Prueba() {
      for (int i{}; i < 2; i += 1) {
         if (!ran_[i]) { std::println("P{} no ha llegado a ejecutarse", i + 1); }
      }
      auto mark = [this](int i) { return ok_[i] && ran_[i] ? "✅" : "❌"; };
      std::println("Resultado: P1 {}  P2 {}", mark(0), mark(1));
   }

   // From now on, the checks are of P1 or of P2
   void p(int n, std::string_view what) {
      p_       = n - 1;
      ran_[p_] = true;
      std::println("P{} ({})", n, what);
   }
   // The check: what your code gives must be what is expected
   template <typename T>
   void expect(std::string_view what, T const& got, T const& want) {
      check(what, got == want, show(want), show(got));
   }
   // Numbers with decimals are compared with a margin of 0.001
   void expect(std::string_view what, float got, float want) {
      check(what, near(got, want), show(want), show(got));
   }
   // A text against a literal
   void expect(std::string_view what, std::string const& got, char const* want) {
      expect(what, got, std::string{ want });
   }
   // A condition that must be true (the message says what was expected)
   void expect_true(std::string_view what, bool ok, std::string_view detail = "") {
      check(what, ok, "que se cumpla", std::string{ detail.empty() ? "no se cumple" : detail });
   }

private:
   // The program was stopped: what was running, and the result with what was checked
   static void stopped(int signal) {
      std::fflush(stdout);
      char const* why{ "se usa un valor que no está (un expected o un optional sin valor...)" };
      if (signal == SIGALRM) { why = "no termina: ¿un bucle que no acaba?"; }
      if (signal == SIGFPE)  { why = "una división por cero"; }
      if (signal == SIGSEGV) { why = "se usa algo que no existe (un índice fuera de rango...)"; }
      std::println("\n❌ El programa se ha parado en P{}: {}.", current->p_ + 1, why);
      std::println("   Mira el código que falta o que has escrito: lo ha parado la "
                   "comprobación que sigue a la última que sale arriba.");
      bool const p1{ current->p_ == 1 && current->ran_[0] && current->ok_[0] };
      std::println("Resultado: P1 {}  P2 ❌", p1 ? "✅" : "❌");
      std::fflush(stdout);
      _exit(1);
   }
   static inline Prueba* current{ nullptr };

   void check(std::string_view what, bool ok, std::string const& want
            , std::string const& got) {
      if (ok) {
         std::println("   ✅ {}", what);
         return;
      }
      ok_[p_] = false;
      std::println("   ❌ {}: se espera {}, tu código da {}", what, want, got);
   }

   bool ok_[2]{ true, true };
   bool ran_[2]{ false, false };
   int  p_{ 0 };
};

//-----------------------------------------------------------------------------
// Small trees for the tests. The leaves, with an answer that does not depend on what the
// fighter knows (while its percept has no rival, is on the stage and has no fatigue):
//   OK    an action that succeeds, always ("Volver al escenario")
//   RUN   an action that goes on, always ("Vigilar")
//   FAIL  an action that fails, always ("Golpear", with no rival to hit)
//-----------------------------------------------------------------------------
namespace rows {
inline constexpr BtNodeDesc OK  { .kind = NodeKind::Act, .what = RECOVER };
inline constexpr BtNodeDesc RUN { .kind = NodeKind::Act, .what = GUARD };
inline constexpr BtNodeDesc FAIL{ .kind = NodeKind::Act, .what = STRIKE };
} // namespace rows

// The tree of some rows, or the program stops: the rows of a test are always right
inline BehaviourTree make_tree(std::span<BtNodeDesc const> table) {
   auto built{ build_bt(table) };
   if (!built) {
      std::println(stderr, "build_bt: error en la fila {}", built.error().row);
      std::terminate();
   }
   return *built;
}

// A fighter that thinks with a tree, as SceneGame::think does it: the same memory of the
// tree each time, and a new trace
struct Rig {
   AiComponent   ai{};
   std::uint32_t now{};

   Status think(BehaviourTree const& tree) {
      ai.last = {};
      Context ctx{ .ai = ai, .now = now };
      ai.result = tree.run(ctx);
      now += 1;
      return ai.result;
   }
   [[nodiscard]] std::uint32_t mem(std::size_t i) const { return ai.memory.of[i]; }
   [[nodiscard]] bool          ran(std::size_t i) const { return ai.last.ran[i]; }
   [[nodiscard]] Status        status(std::size_t i) const { return ai.last.status[i]; }
   [[nodiscard]] std::int32_t  score(std::size_t i) const { return ai.last.score[i]; }
};

// The weights of a profile, in the order of Opt: fight, zone, centre, heal, rest
inline Profile weights(std::int32_t fight, std::int32_t zone, std::int32_t centre
                     , std::int32_t heal, std::int32_t rest) {
   Profile p{};
   p.weight = { fight, zone, centre, heal, rest };
   return p;
}

// What a test can say about a Profile in one line
inline std::string show(Profile const& p) {
   return std::format("{} walk {:.2f} P {} R {} pesos {} {} {} {} {}", p.name.view()
                    , p.walk, p.think_every, p.react, p.weight[0], p.weight[1]
                    , p.weight[2], p.weight[3], p.weight[4]);
}
