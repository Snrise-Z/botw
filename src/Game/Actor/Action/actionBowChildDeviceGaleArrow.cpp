#include "Game/Actor/Action/actionBowChildDeviceGaleArrow.h"

#include <math/seadMathCalcCommon.h>

namespace uking::action {

BowChildDeviceGaleArrow::BowChildDeviceGaleArrow(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BowChildDeviceGaleArrow::~BowChildDeviceGaleArrow() = default;

bool BowChildDeviceGaleArrow::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BowChildDeviceGaleArrow::enter_(ksys::act::ai::InlineParamPack*) {
    mOrbitAngle = *mID_d * sead::Mathf::piHalf();
    mSpinAngle = 0.0f;
    mRotateSpeed = 0.0f;
    mMoveSpeed = 0.1f;
    mState = State::Orbiting;
    mOpenRequested = false;
}

void BowChildDeviceGaleArrow::leave_() {
    ksys::act::ai::Action::leave_();
}

void BowChildDeviceGaleArrow::loadParams_() {
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mRotateSpeedMax_s, "RotateSpeedMax");
    getStaticParam(&mRotateAccel_s, "RotateAccel");
    getStaticParam(&mRotateOffset_s, "RotateOffset");
    getStaticParam(&mCenterOffset_s, "CenterOffset");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

void BowChildDeviceGaleArrow::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
