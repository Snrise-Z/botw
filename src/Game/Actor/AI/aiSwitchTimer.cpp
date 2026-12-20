#include "Game/Actor/AI/aiSwitchTimer.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SwitchTimer::SwitchTimer(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwitchTimer::~SwitchTimer() = default;

bool SwitchTimer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwitchTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    if (actor->checkLinkBasicSig() ||
        (actor->hasPlacementLinkForBasicSig() && actor->checkBasicSig())) {
        mWaitTimer = 0;
        changeChild("オン待機");
    } else {
        mWaitTimer = 0;
        changeChild("オフ待機");
    }
}

// NON_MATCHING: the boolean result of the wait-timer chase is tested with a different
// conditional-branch form on each path. The instruction count and the logic are identical.
void SwitchTimer::calc_() {
    auto* actor = mActor;

    getCurrentChild();
    actor->refreshState();

    if (actor->hasPlacementLinkForBasicSig() && !actor->checkBasicSig()) {
        mWaitTimer = 0;
        if (isCurrentChild("オフ"))
            return;
        // Restart the wait together with the switch to the off child.
        mWaitTimer = 0;
        changeChild("オフ");
        return;
    }

    auto* wait_time = mWaitTime_m;
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (!sead::Mathf::chase(&mWaitTimer, *wait_time, delta))
        return;

    if (isCurrentChild("オフ待機") || isCurrentChild("オフ")) {
        mWaitTimer = 0;
        changeChild("オン");
    } else if (isCurrentChild("オン待機") || isCurrentChild("オン")) {
        mWaitTimer = 0;
        changeChild("オフ");
    }
}

void SwitchTimer::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwitchTimer::loadParams_() {
    getMapUnitParam(&mWaitTime_m, "WaitTime");
}

}  // namespace uking::ai
