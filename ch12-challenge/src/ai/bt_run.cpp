// Running node i: a switch on its kind. In a tree of code every kind of node is a class
// and running one is a virtual call (update). Here every node is a BtNode: the switch
// chooses what to do with it. A new kind of node is a new case here.
//   - a node with children: the function of its kind (ai/bt_<kind>.cpp)
//   - Check: Success if its question holds for what the fighter knows, Failure if not
//   - Act: the text of the action becomes what the fighter is doing, and the action
//     runs: it answers how it is going
// Every run is written down for the HUD: the node ran, and what it answered.
#include "bt.hpp"
#include <ai/players.hpp>
#include <cmp/entity.hpp>

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Status
BehaviourTree::run(std::size_t i, Context& ctx) const {
   BtNode const& n{ nodes[i] };
   Status s{ Status::Failure };
   switch (n.kind) {
   case NodeKind::Sequence:  s = sequence(i, ctx);   break;
   case NodeKind::Selector:  s = selector(i, ctx);   break;
   case NodeKind::Priority:  s = priority(i, ctx);   break;
   case NodeKind::Parallel:  s = parallel(i, ctx);   break;
   case NodeKind::While:     s = while_(i, ctx);     break;
   case NodeKind::Inverter:  s = inverter(i, ctx);   break;
   case NodeKind::Repeat:    s = repeat(i, ctx);     break;
   case NodeKind::Utility:   s = utility(i, ctx);    break;
   case NodeKind::Check:
      s = QUESTIONS[n.what].holds(ctx.ai.seen) ? Status::Success
                                               : Status::Failure;
      break;
   case NodeKind::Act:
      ctx.ai.order.doing = n.text;
      s = ACTIONS[n.what].run(ctx);
      break;
   }
   ctx.ai.last.status[i] = s;
   ctx.ai.last.ran[i]    = true;
   return s;
}
