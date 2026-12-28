#include "Game/Actor/AI/aiFirstSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

FirstSelect::FirstSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

FirstSelect::~FirstSelect() = default;

bool FirstSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool FirstSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool FirstSelect::init_(sead::Heap* heap) {
    mIsFirstEntry = true;
    return true;
}

void FirstSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool returning_from_demo = mActor->getRootAi()->getRootAiFlags().isOnBit(7);
    if (returning_from_demo && *mResetFromDemo_s)
        mIsFirstEntry = true;

    if (mIsFirstEntry)
        changeChild("初回", params);
    else
        changeChild("二回目以降", params);
    mIsFirstEntry = false;
}

// Selection only happens on entry. Ai::calc() still updates the selected child.
void FirstSelect::calc_() {}

void FirstSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void FirstSelect::loadParams_() {
    getStaticParam(&mResetFromDemo_s, "ResetFromDemo");
}

}  // namespace uking::ai
