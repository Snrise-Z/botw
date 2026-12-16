#include "Game/Actor/AI/aiSeqDynamicTimeredTwoAction.h"

namespace uking::ai {

SeqDynamicTimeredTwoAction::SeqDynamicTimeredTwoAction(const InitArg& arg)
    : SeqTimeredTwoAction(arg) {}

// NON_MATCHING: pure codegen difference. The compiler keeps a tail call to the trivial
// SeqTimeredTwoAction destructor instead of branching straight to the Ai destructor.
SeqDynamicTimeredTwoAction::~SeqDynamicTimeredTwoAction() = default;

s32 SeqDynamicTimeredTwoAction::getFirstActionTime() const {
    return *mDynFirstActionTime_d;
}

s32 SeqDynamicTimeredTwoAction::getSecondActionTime() const {
    return *mDynSecondActionTime_d;
}

s32 SeqDynamicTimeredTwoAction::getAllActionTime() const {
    return *mDynAllActionTime_d;
}

void SeqDynamicTimeredTwoAction::loadParams_() {
    SeqTimeredTwoAction::loadParams_();
    getDynamicParam(&mDynFirstActionTime_d, "DynFirstActionTime");
    getDynamicParam(&mDynSecondActionTime_d, "DynSecondActionTime");
    getDynamicParam(&mDynAllActionTime_d, "DynAllActionTime");
}

}  // namespace uking::ai
