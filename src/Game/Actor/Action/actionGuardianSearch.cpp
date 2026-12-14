#include "Game/Actor/Action/actionGuardianSearch.h"

#include "Game/Actor/actGuardian.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

GuardianSearch::GuardianSearch(const InitArg& arg) : GuardianActionBase(arg) {}

GuardianSearch::~GuardianSearch() = default;

bool GuardianSearch::init_(sead::Heap* heap) {
    return GuardianActionBase::init_(heap);
}

// NON_MATCHING: the compiler selects the new mode with a branch chain where the original used a
// conditional-select; the selected mode values and the condition are identical.
void GuardianSearch::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianActionBase::enter_(params);
    playAS("Wait", true, 0, 0, -1.0);

    mWaitTimer = *mWaitFrame_s;
    mFlags.set(Flag::Changeable);

    auto* guardian = getGuardianActor();
    if (!guardian)
        return;

    const s32 mode = *mLost_s ? 6 : 1;
    guardian->setMode(*mLost_s && mode == guardian->mMode ? 7 : mode);
}

void GuardianSearch::leave_() {
    GuardianActionBase::leave_();
}

void GuardianSearch::loadParams_() {
    GuardianActionBase::loadParams_();
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mLost_s, "Lost");
}

void GuardianSearch::calc_() {
    GuardianActionBase::calc_();
    ksys::Timer::update(&mWaitTimer, -1.0);
    if (mWaitTimer <= 0.0f)
        setFinished();
}

}  // namespace uking::action
