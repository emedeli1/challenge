// Inverter (NOT): Success becomes Failure, and Failure becomes Success. Running stays
#include "bt.hpp"

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Status
BehaviourTree::inverter(std::size_t i, Context& ctx) const {
   Status const s{ run(nodes[i].children[0], ctx) };
   if (s == Status::Success) { return Status::Failure; }
   if (s == Status::Failure) { return Status::Success; }
   return s;
}
