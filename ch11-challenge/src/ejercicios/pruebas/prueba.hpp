#pragma once
// What every test of the exercises uses: how a test says what it checks, a way to look
// inside the scene (Probe), and a few things to make small trees (Rig, the rows OK, RUN...).
// Do not change these files: they are the tests.
//
// Every case has two tests:
//   P1  what usually happens
//   P2  the limits: the smallest, the largest, the equal, none at all...
#include <array>
#include <cmath>
#include <cstdlib>
#include <format>
#include <optional>
#include <print>
#include <string>
#include <string_view>
#include <utility>
#include <ai/players.hpp>
#include <ai/squad.hpp>
#include <ai/trees.hpp>
#include <scn/scene_game.hpp>

// The inside of the scene and the pool, for the tests: they are its friends
struct Probe {
   static EntityManager&  EM(SceneGame& s)               { return s.EM_; }
   static BallPool&       balls(SceneGame& s)            { return s.balls_; }
   static Blackboard&     squad(SceneGame& s, int team)  {
      return s.squads_[static_cast<std::size_t>(team)];
   }
   static void            fly(SceneGame& s)              { s.balls_fly(); }
   static void            hit(SceneGame& s)              { s.balls_hit(); }
   static void            set_tick(SceneGame& s, std::uint32_t t) { s.tick_ = t; }
   static std::optional<Ball>& slot(BallPool& p, std::size_t i) { return p.slots_[i]; }
};

// How a value is shown in a message
inline std::string show(bool b)          { return b ? "sí" : "no"; }
inline std::string show(int n)           { return std::to_string(n); }
inline std::string show(std::size_t n)   { return std::to_string(n); }
inline std::string show(std::uint32_t n) { return std::to_string(n); }
inline std::string show(std::uint8_t n)  { return std::to_string(n); }
inline std::string show(float f)         { return std::format("{:.2f}", f); }
inline std::string show(Status s) {
   return std::string{ STATUS_NAME[std::to_underlying(s)] };
}
inline std::string show(Vec2 v) {
   return std::format("({:.2f}, {:.2f})", v.x(), v.y());
}
inline std::string show(std::string const& s) { return s.empty() ? "ninguno" : s; }
inline std::string show(EntityRef r) {
   return r.index == EntityRef::NOBODY
        ? "nadie" : std::format("hueco {}, generación {}", r.index, r.gen);
}

// Which entity a pointer points to: its slot in the EntityManager
struct Slot {
   int i;                                   // -1: nullptr
   bool operator==(Slot const&) const = default;
};
inline Slot slot_of(EntityManager const& EM, Entity const* e) {
   if (!e) { return { -1 }; }
   return { static_cast<int>(e - EM.entities().data()) };
}
inline std::string show(Slot s) {
   return s.i < 0 ? "nullptr" : std::format("la entidad del hueco {}", s.i);
}

inline bool near(float a, float b) { return std::abs(a - b) < 0.001f; }
inline bool near(Vec2 a, Vec2 b)   { return near(a.x(), b.x()) && near(a.y(), b.y()); }

// The tests of one case. It prints each check and, at the end, P1 and P2
struct Prueba {
   explicit Prueba(std::string_view title) { std::println("\n== {}", title); }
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
   // Vectors and numbers with decimals are compared with a margin of 0.001
   void expect(std::string_view what, Vec2 const& got, Vec2 const& want) {
      expect_near(what, got, want);
   }
   void expect(std::string_view what, float got, float want) {
      expect_near(what, got, want);
   }
   // The same, for numbers with decimals (at most 0.001 apart)
   void expect_near(std::string_view what, float got, float want) {
      check(what, near(got, want), show(want), show(got));
   }
   void expect_near(std::string_view what, Vec2 got, Vec2 want) {
      check(what, near(got, want), show(want), show(got));
   }

private:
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
// Small trees for the tests. The rows of a leaf with a known answer:
//   OK    an action that succeeds, always ("Pararme")
//   RUN   an action that goes on, always ("Vigilar la zona")
//   SEE   a question: yes if the percept has sees_rival
//   KNOW  a question: yes if the percept has squad_knows
//-----------------------------------------------------------------------------
namespace rows {
inline constexpr BtNodeDesc OK  { .kind = NodeKind::Act,   .what = STOP };
inline constexpr BtNodeDesc RUN { .kind = NodeKind::Act,   .what = GUARD_ZONE };
inline constexpr BtNodeDesc SEE { .kind = NodeKind::Check, .what = SEES_RIVAL };
inline constexpr BtNodeDesc KNOW{ .kind = NodeKind::Check, .what = SQUAD_KNOWS };
} // namespace rows

inline std::string text_of_build(std::expected<BehaviourTree, BuildError> const& r) {
   if (r) { return std::format("árbol de {} nodos", r->nodes.size()); }
   return std::format("error en la fila {}: {}", r.error().row
                    , PROBLEM_NAME[std::to_underlying(r.error().problem)]);
}

// The tree of some rows, or the program stops: the rows of a test are always right
inline BehaviourTree make_tree(std::span<BtNodeDesc const> table) {
   auto built{ build_bt(table) };
   if (!built) {
      std::println(stderr, "build_bt: {}", text_of_build(built));
      std::terminate();
   }
   return *built;
}

// A percept with what the tests need to change
inline Percept percept(bool sees = false, bool knows = false) {
   Percept p{};
   p.sees_rival  = sees;
   p.squad_knows = knows;
   return p;
}

// A player that thinks with a tree, as SceneGame::think does it: a new order and a new
// trace each time, and the same memory of the tree
struct Rig {
   AiComponent   ai{};
   Blackboard    squad{};
   std::uint32_t now{};

   Status think(BehaviourTree const& tree, Percept const& p) {
      ai.seen  = p;
      ai.order = { .doing = "", .to = p.me, .speed = 0.0f };
      ai.last  = {};
      Context ctx{ .ai = ai, .squad = squad, .now = now };
      ai.result = tree.run(ctx);
      now += 1;
      return ai.result;
   }
   [[nodiscard]] std::uint32_t mem(std::size_t i) const { return ai.memory.of[i]; }
   [[nodiscard]] bool          ran(std::size_t i) const { return ai.last.ran[i]; }
   [[nodiscard]] Status        status(std::size_t i) const { return ai.last.status[i]; }
   [[nodiscard]] std::string   doing() const { return std::string{ ai.order.doing }; }
};

// What an action writes as "doing"
inline std::string doing_of(std::uint8_t action) {
   return std::string{ ACTIONS[action].text };
}

// The answers of several runs, as one text: "ÉXITO, FALLO, EN CURSO"
inline std::string join(std::initializer_list<Status> list) {
   std::string out;
   for (Status s : list) { out += (out.empty() ? "" : ", ") + show(s); }
   return out;
}
