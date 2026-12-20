#include "Game/Actor/AI/aiSwitchTimeLag.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SwitchTimeLag::SwitchTimeLag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwitchTimeLag::~SwitchTimeLag() = default;

bool SwitchTimeLag::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwitchTimeLag::enter_(ksys::act::ai::InlineParamPack* params) {
    mWaitTimer = 0;
}

// NON_MATCHING: the reset of the wait timer is scheduled at a different position relative to
// the address calculation of the child name in the two paths that switch children. The
// instruction count and the logic are identical.
void SwitchTimeLag::calc_() {
    auto* actor = mActor;

    if (!actor->checkBasicSig()) {
        mWaitTimer = 0;
        if (isCurrentChild("オフ"))
            return;
        // Restart the wait together with the switch to the off child.
        mWaitTimer = 0;
        changeChild("オフ");
        return;
    }

    // Wait for the configured time before turning on, keeping the actor awake meanwhile.
    auto* wait_time = mWaitTime_m;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    const bool finished = sead::Mathf::chase(&mWaitTimer, *wait_time, delta);
    if (!finished)
        actor->refreshState();

    if (!isCurrentChild("オン") && finished) {
        mWaitTimer = 0;
        changeChild("オン");
    }
}

void SwitchTimeLag::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwitchTimeLag::loadParams_() {
    getMapUnitParam(&mWaitTime_m, "WaitTime");
}

}  // namespace uking::ai
