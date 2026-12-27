#include "KingSystem/Event/evtActionBase.h"

namespace ksys::evt {

// NON_MATCHING: The compiler combines the two adjacent bool stores in each ActionDoneHandler.
ActionBase::ActionBase(const evfl::ResAction* action, ActorBase* parent)
    : mParent(parent), mResAction(action) {
    for (auto& slot : mSlots)
        slot.context = nullptr;
}

ActionBase::~ActionBase() = default;

}  // namespace ksys::evt
