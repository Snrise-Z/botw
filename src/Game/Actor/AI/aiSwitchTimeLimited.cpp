#include "Game/Actor/AI/aiSwitchTimeLimited.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SwitchTimeLimited::SwitchTimeLimited(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwitchTimeLimited::~SwitchTimeLimited() = default;

bool SwitchTimeLimited::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwitchTimeLimited::enter_(ksys::act::ai::InlineParamPack* params) {
    mWaitTimer = 0;
    changeChild("オフ");
}

// NON_MATCHING: the boolean result of the wait-timer chase is tested with a different
// conditional-branch form on each path, and the reset of the wait timer is scheduled at a
// different position relative to the address calculation of the child name. The instruction
// count and the logic are identical.
void SwitchTimeLimited::calc_() {
    auto* actor = mActor;
    const bool signal_on = actor->checkBasicSig();

    if (isCurrentChild("オフ")) {
        if (signal_on) {
            mWaitTimer = 0;
            changeChild("オン");
        }
        return;
    }

    if (!isCurrentChild("オン"))
        return;

    // The signal came back on: the switch stays on and the off timer is reset.
    if (signal_on) {
        mWaitTimer = 0;
        return;
    }

    // The signal is off: stay on for the configured time before turning off.
    actor->refreshState();
    auto* wait_time = mWaitTime_m;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    const bool finished = sead::Mathf::chase(&mWaitTimer, *wait_time, delta);
    if (!finished)
        return;

    mWaitTimer = 0;
    changeChild("オフ");
}

void SwitchTimeLimited::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwitchTimeLimited::loadParams_() {
    getMapUnitParam(&mWaitTime_m, "WaitTime");
}

}  // namespace uking::ai
