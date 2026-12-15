#include "Game/Actor/Action/actionOneHandActionWithLegTurn.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actBoneLookAtTracker.h"

namespace uking::action {

OneHandActionWithLegTurn::OneHandActionWithLegTurn(const InitArg& arg) : AttackWithAS(arg) {
    uking::act::initBoneLookAtTracker(&mTracker, mActor);
}

OneHandActionWithLegTurn::~OneHandActionWithLegTurn() {
    uking::act::destroyBoneLookAtTracker(&mTracker);
}

bool OneHandActionWithLegTurn::init_(sead::Heap* heap) {
    return AttackWithAS::init_(heap);
}

void OneHandActionWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    AttackWithAS::enter_(params);

    mTracker.mRotOffsetMax = *mRotOffsetMax_s;
    mTracker.mRotOffsetMin = *mRotOffsetMin_s;
    mTracker.mBaseTargetPos = *mBaseTargetPos_s;
    mTracker.mTraceDistFar = *mTraceDistFar_s;
    mTracker.mTraceDistNear = *mTraceDistNear_s;
    mTracker.mTraceLRAngleMax = *mTraceLRAngleMax_s;
    mTracker.mTraceLRAngleMin = *mTraceLRAngleMin_s;
    mTracker.mIsActive = true;

    uking::act::bindBoneLookAtTracker(&mTracker, mTargetPos_d, mShoulderBoneName_s);
}

void OneHandActionWithLegTurn::leave_() {
    uking::act::unbindBoneLookAtTracker(&mTracker);
    AttackWithAS::leave_();
}

void OneHandActionWithLegTurn::loadParams_() {
    AttackWithAS::loadParams_();
    getStaticParam(&mTraceLRAngleMax_s, "TraceLRAngleMax");
    getStaticParam(&mTraceLRAngleMin_s, "TraceLRAngleMin");
    getStaticParam(&mTraceDistFar_s, "TraceDistFar");
    getStaticParam(&mTraceDistNear_s, "TraceDistNear");
    getStaticParam(&mShoulderBoneName_s, "ShoulderBoneName");
    getStaticParam(&mRotOffsetMin_s, "RotOffsetMin");
    getStaticParam(&mRotOffsetMax_s, "RotOffsetMax");
    getStaticParam(&mBaseTargetPos_s, "BaseTargetPos");
}

// NON_MATCHING: the compiler lays the stack frame out differently (the safe-string temporary
// sits 8 bytes higher in a 0x10 larger frame); every instruction and the logic are identical.
void OneHandActionWithLegTurn::calc_() {
    AttackWithAS::calc_();

    sead::SafeString event_name;
    if (uking::ai::checkASHoldEventActive(mActor, 0x2c, &event_name, false, false)) {
        if (event_name != "Stop")
            uking::act::updateBoneLookAtTracker(&mTracker, mTargetPos_d);
    } else {
        uking::act::scaleBoneLookAtRotation(&mTracker, 50.0f);
    }
}

}  // namespace uking::action
