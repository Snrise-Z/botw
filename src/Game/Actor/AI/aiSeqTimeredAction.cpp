#include "Game/Actor/AI/aiSeqTimeredAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

SeqTimeredAction::SeqTimeredAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqTimeredAction::~SeqTimeredAction() = default;

bool SeqTimeredAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqTimeredAction::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("行動", params);
    mTimer = 0;
}

void SeqTimeredAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqTimeredAction::loadParams_() {
    getStaticParam(&mActionTime_s, "ActionTime");
}

void SeqTimeredAction::calc_() {
    ksys::Timer::update(&mTimer, 1.0f);

    auto* child = getCurrentChild();
    if (child->isFinished()) {
        setFinished();
        return;
    }
    if (child->isFailed()) {
        setFailed();
        return;
    }
    if (!child->isChangeable())
        return;
    if (*mActionTime_s < 1)
        return;
    if (static_cast<s32>(mTimer) > *mActionTime_s)
        setFinished();
}

}  // namespace uking::ai
