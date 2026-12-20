#include "Game/Actor/Action/actionSwimMoveASHoldEvent.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadStringUtil.h>

#include "Game/Actor/AI/aiUtil.h"

namespace uking::action {

SwimMoveASHoldEvent::SwimMoveASHoldEvent(const InitArg& arg) : SwimMoveBase(arg) {}

// NON_MATCHING: codegen only. SwimMoveBase's destructor is defined out of line, so this build
// emits a call to it instead of inlining it as the original does; the destruction order is
// identical.
SwimMoveASHoldEvent::~SwimMoveASHoldEvent() {}

void SwimMoveASHoldEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    SwimMoveBase::enter_(params);

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mASFinishTimer = -10.0f;
}

// NON_MATCHING: the compiler assigns the hold event and the parsed speed different stack slots.
void SwimMoveASHoldEvent::updateMoveSpeed(f32 targetSpeed, f32 speed, f32 maxSpeed, f32 floatDepth,
                                          f32 minSpeed) {
    uking::ai::ASHoldEvent event;
    if (!uking::ai::checkASHoldEventStart(mActor, 0x2f, &event, 0, 0)) {
        mSpeedVFR *= *mPosReduceRatio_s;
    } else {
        f32 target = maxSpeed;
        if (!event.mASName.isEmpty())
            sead::StringUtil::tryParseF32(&target, event.mASName);

        if (speed * 2.5f < targetSpeed) {
            mSpeedVFR.chase(target * 0.5f, target * 0.05f);
        } else if (minSpeed >= floatDepth) {
            mSpeedVFR.lerp(target, sead::Mathf::min(2.0f / event.mDuration, 1.0f));
        } else {
            mSpeedVFR.chase(0.0f, target * 0.33f);
        }
    }

    mSpeedVFR.setToMin(minSpeed);
    mSpeedVFR.updateStats();
}

void SwimMoveASHoldEvent::loadParams_() {
    SwimMoveBase::loadParams_();
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
