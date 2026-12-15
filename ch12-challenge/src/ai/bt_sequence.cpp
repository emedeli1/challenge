// Sequence: this, then that. It runs its children in order, from the one it is on,
// IN THE SAME tick, while they succeed:
//   - a child is Running: so is the sequence, and the fighter remembers that child
//   - a child fails: the sequence fails, and starts again from the first next time
//   - every child succeeded: the sequence succeeds, and starts again from the first
#include "bt.hpp"
#include <cmp/entity.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Status
BehaviourTree::sequence(std::size_t i, Context& ctx) const {
   auto const&    kids{ nodes[i].children };
   std::uint32_t& at{ ctx.ai.memory.of[i] };          // the child it is on
   while (at < kids.size()) {
      Status const s{ run(kids[at], ctx) };
      if (s == Status::Running) { return Status::Running; }
      if (s == Status::Failure) {
         at = 0;
         return Status::Failure;
      }
      at += 1;
   }
   at = 0;
   return Status::Success;
}
