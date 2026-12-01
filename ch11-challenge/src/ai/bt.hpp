#pragma once
// A behaviour tree (BT) made of DATA. The same kinds of node as in the trees of code,
// and a few new ones, but another way to keep them:
//
//   trees of code   every node is an object of its own class (Sequence, Selector...),
//                   each one in the heap, and a parent USES its children through
//                   pointers. Running a node is a virtual call: update()
//   tree of data    the tree is ONE array of nodes, all of the same type (BtNode). A
//                   node says what kind it is (kind), and its children are NUMBERS:
//                   their positions in the array. Running a node is a switch on its
//                   kind (ai/bt_run.cpp)
//
// And the tree is not written in code, node by node: it is described by a TABLE, one
// row per node (BtNodeDesc). build_bt reads the table and builds the array, after
// checking it (ai/bt_build.cpp). A designer changes how a team plays by changing its
// table (ai/trees.cpp), not the code of the nodes.
//
// The kinds of node:
//   Sequence   runs its children in order while they succeed: "this, then that"
//   Selector   runs its children in order until one does not fail: "this, or else that"
//   Priority   like a Selector, but from the first child EVERY time: a child with more
//              priority interrupts the one that was running
//   Parallel   runs ALL its children every time: the first one is the main one, and
//              the others go along with it ("move AND shoot")
//   While      a question and a child: it runs the child only while the answer is yes
//   Inverter   NOT: Success becomes Failure, and Failure becomes Success
//   Repeat     runs its child until it has succeeded n times ("a burst of 3 shots")
//   Check      a leaf: a question about what the player knows (n = 1: negated)
//   Act        a leaf: an action
//
// A composite goes on with its next child IN THE SAME tick, and the tree is SHARED by
// every player of a team, so what ONE player is doing (which child it is on, when its
// time ends) lives in the player, in its BtMemory: one number per node. The tree only
// keeps what is the same for everyone.
#include <array>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <expected>
#include <initializer_list>
#include <span>
#include <string_view>
#include <vector>
#include <ai/agent.hpp>

enum class Status : std::uint8_t { Success, Failure, Running };
inline constexpr std::array<std::string_view, 3> STATUS_NAME {
   "ÉXITO", "FALLO", "EN CURSO"
};

enum class NodeKind : std::uint8_t {
   Sequence, Selector, Priority, Parallel, While, Inverter, Repeat, Check, Act
};

// The most nodes a tree can have, and the most children a node keeps
inline constexpr std::size_t MAX_NODES{ 32 };
inline constexpr std::size_t MAX_CHILDREN{ 4 };

//-----------------------------------------------------------------------------
// The children of a node: a short list of row numbers. It is a small array INSIDE the
// object (std::array) and a size that says how many of its places are in use. Its
// capacity is fixed (CAPACITY), as the one of a std::vector is when it cannot grow.
// Why not a std::vector? A table is constexpr: it is made by the compiler and lives in
// the program, so nothing in a row can ask the heap for memory, and a std::vector does.
//-----------------------------------------------------------------------------
struct Children {
   static constexpr std::size_t CAPACITY{ 8 };

   constexpr Children() = default;
   // { 2, 3 }: two children. More than CAPACITY is a mistake in the table: in a constexpr
   // table it does not compile
   constexpr Children(std::initializer_list<std::uint8_t> rows) {
      for (std::uint8_t row : rows) {
         if (!push_back(row)) { std::terminate(); }
      }
   }

   // Adds a row at the end. If there is no room: false, and nothing changes
   [[nodiscard]] constexpr bool push_back(std::uint8_t row) {
      if (size_ == CAPACITY) { return false; }
      rows_[size_] = row;
      size_ += 1;
      return true;
   }
   [[nodiscard]] constexpr std::size_t  size() const  { return size_; }
   [[nodiscard]] constexpr bool         empty() const { return size_ == 0; }
   [[nodiscard]] constexpr std::uint8_t operator[](std::size_t i) const { return rows_[i]; }
   // Only the places in use: from the first to size_
   [[nodiscard]] constexpr auto begin() const { return rows_.begin(); }
   [[nodiscard]] constexpr auto end() const {
      return rows_.begin() + static_cast<std::ptrdiff_t>(size_);
   }

private:
   std::array<std::uint8_t, CAPACITY> rows_{};
   std::size_t                        size_{};
};

//-----------------------------------------------------------------------------
// The table: one row per node. The children of a row are rows ABOVE it (the children
// are built before their parent), and the root is the LAST row
//-----------------------------------------------------------------------------
struct BtNodeDesc {
   NodeKind         kind{};
   std::string_view name{};       // a composite or a decorator: its name ("" leaves)
   std::uint8_t     what{};       // Check: its question; Act: its action (ai/players.hpp)
   std::uint32_t    n{};          // Repeat: how many times; Check: 1 = negated
   Children         children{};   // their rows (a table may list more than a node keeps)
};

//-----------------------------------------------------------------------------
// The tree: an array of nodes (std::vector), in the order of the table. A node: its
// kind, its text, its numbers and the positions of its children
//-----------------------------------------------------------------------------
struct BtNode {
   NodeKind         kind{};
   std::string_view text{};       // the HUD: its name, or the text of its question
   std::uint8_t     what{};       // or action
   std::uint32_t    n{};
   Children         children{};   // at most MAX_CHILDREN (build_bt checks it)
};

// What a player remembers of the tree: ONE number per node, by its position.
// What it means depends on the kind of node: the child it is on (Sequence, Selector),
// how many times its child has succeeded (Repeat)...
// 0 is "nothing to remember": a new player, or a node that has just finished
struct BtMemory {
   std::array<std::uint32_t, MAX_NODES> of{};
};

// How the last run of a player went, node by node. The HUD draws it
struct BtTrace {
   std::array<Status, MAX_NODES> status{};       // what each node answered
   std::array<bool, MAX_NODES>   ran{};          // the node ran
};

struct AiComponent;    // the player (cmp/entity.hpp)
struct Blackboard;     // what its squad knows (ai/squad.hpp)

// What a node gets when it runs: the player that runs the tree, its squad, the time
struct Context {
   AiComponent&  ai;      // the player: what it knows (ai.seen), its numbers
                          // (ai.traits), its memory of the tree and its order
   Blackboard&   squad;
   std::uint32_t now;     // the tick of the game
};

struct BehaviourTree {
   std::vector<BtNode> nodes{};     // at most MAX_NODES. The root: the last one

   // Runs the tree for a player, from its root. No nodes: Failure
   [[nodiscard]] Status run(Context& ctx) const;
   // Runs node i: a switch on its kind. It also writes down what it answered, for the
   // HUD (ai/bt_run.cpp)
   [[nodiscard]] Status run(std::size_t i, Context& ctx) const;
   // The player forgets what it remembers of node i and of every node under it,
   // because something interrupted it (ai/bt_reset.cpp)
   void reset(std::size_t i, BtMemory& m) const;

   [[nodiscard]] std::size_t root() const { return nodes.size() - 1; }

   // Each kind of node with children, in its own file (ai/bt_<kind>.cpp)
   [[nodiscard]] Status sequence(std::size_t i, Context& ctx) const;
   [[nodiscard]] Status selector(std::size_t i, Context& ctx) const;
   [[nodiscard]] Status priority(std::size_t i, Context& ctx) const;
   [[nodiscard]] Status parallel(std::size_t i, Context& ctx) const;
   [[nodiscard]] Status while_(std::size_t i, Context& ctx) const;
   [[nodiscard]] Status inverter(std::size_t i, Context& ctx) const;
   [[nodiscard]] Status repeat(std::size_t i, Context& ctx) const;
   // UNTIL: a question and a child (ai/bt_until.cpp; the game does not use it)
   [[nodiscard]] Status until_(std::size_t i, Context& ctx) const;
};

//-----------------------------------------------------------------------------
// From the table to the tree (ai/bt_build.cpp). A table is written by hand, so it can
// be wrong: build_bt gives the tree, or what is wrong and in which row
//-----------------------------------------------------------------------------
enum class BuildProblem : std::uint8_t {
   Empty, TooManyNodes, ChildNotBuilt, TooManyChildren, WrongChildren, NoQuestion
 , NoAction, ZeroRepeats
};
inline constexpr std::array<std::string_view, 8> PROBLEM_NAME {
     "la tabla está vacía", "demasiados nodos", "un hijo que aún no existe"
   , "demasiados hijos", "no tiene los hijos que pide su tipo"
   , "una pregunta que no existe", "una acción que no existe"
   , "un Repetir que repite 0 veces"
};
struct BuildError {
   BuildProblem problem{};
   std::size_t  row{};
};
// How many children each kind of node needs: from min to max
struct ChildCount { std::size_t min, max; };
[[nodiscard]] ChildCount children_of(NodeKind kind);

[[nodiscard]] std::expected<BehaviourTree, BuildError>
build_bt(std::span<BtNodeDesc const> table);

//-----------------------------------------------------------------------------
// The tree of the HUD, as rows: one row per node, from the root down, each child under
// its parent (ai/bt_rows.cpp). The render system draws them
//-----------------------------------------------------------------------------
struct BtRow {
   std::size_t node{};       // its position in the tree
   std::size_t level{};      // the root 0, its children 1...
};
using BtRows = std::vector<BtRow>;
void bt_rows(BehaviourTree const& t, std::size_t i, std::size_t level, BtRows& rows);
