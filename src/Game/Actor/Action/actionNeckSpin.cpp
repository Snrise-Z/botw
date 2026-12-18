#include "Game/Actor/Action/actionNeckSpin.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

NeckSpin::NeckSpin(const InitArg& arg) : StopASPlay(arg) {}

bool NeckSpin::init_(sead::Heap* heap) {
    return StopASPlay::init_(heap);
}

void NeckSpin::enter_(ksys::act::ai::InlineParamPack* params) {
    StopASPlay::enter_(params);

    auto* actor = mActor;
    sead::Vector3f bone_pos;
    uking::ai::getActorBonePos(&bone_pos, actor);

    mSpinSpeedVFR.value = *mSpinSpeed_s / 30.0f;
    mSpinSpeedVFR.prev_value = mSpinSpeedVFR.value;

    mNeckAngle = uking::ai::getBoneControlTotalOffsetAngleLRMaybe(actor);
    updateNeckSpin();

    mFlags.set(Flag::Changeable);
}

void NeckSpin::leave_() {
    uking::ai::clearBoneControlLookAnglesMaybe(mActor);
    StopASPlay::leave_();
}

void NeckSpin::loadParams_() {
    StopASPlay::loadParams_();
    getStaticParam(&mSpinSpeed_s, "SpinSpeed");
    getStaticParam(&mNeckUDAngle_s, "NeckUDAngle");
}

void NeckSpin::calc_() {
    mSpinSpeedVFR.updateStats();
    updateNeckSpin();
    StopASPlay::calc_();
}

f32 NeckSpin::getSpinSpeed() const {
    return mSpinSpeedVFR.mean;
}

void NeckSpin::updateNeckSpin() {
    mNeckAngle += getSpinSpeed();
    mNeckAngle = sead::Mathf::roundAngle(mNeckAngle);
    uking::ai::setBoneControlLookAnglesMaybe(mActor, mNeckAngle, *mNeckUDAngle_s);
}

}  // namespace uking::action
