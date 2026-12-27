#include "Game/Actor/Action/actionDungeonRotateBase.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndEnvSoundChannel.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

DungeonRotateBase::DungeonRotateBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DungeonRotateBase::~DungeonRotateBase() {
    if (mRotateHandle) {
        delete mRotateHandle;
        mRotateHandle = nullptr;
    }
    if (mFixedProxyRotateHandle) {
        delete mFixedProxyRotateHandle;
        mFixedProxyRotateHandle = nullptr;
    }
}

bool DungeonRotateBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DungeonRotateBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void DungeonRotateBase::leave_() {
    if (mRotateHandle)
        ksys::snd::env::fadeChannel(*mRotateHandle);
    if (mFixedProxyRotateHandle)
        ksys::snd::env::fadeChannel(*mFixedProxyRotateHandle);
}

void DungeonRotateBase::initTargetRotateSpeed() {
    mTargetRotateSpeed = sead::Mathf::deg2rad(*mTiltAngularSpeed_m);
}

inline f32 DungeonRotateBase::getControlledRotateSpeed() const {
    auto* actor = mActor;
    const f32 speed = mTargetRotateSpeed;
    return actor->checkVelocityControlSignal() ? speed * *mVelocityControlRate_m : speed;
}

void DungeonRotateBase::initCurrentRotateSpeed() {
    mCurrentRotateSpeed = getControlledRotateSpeed();
}

void DungeonRotateBase::setRotateAccel(f32 speed) {
    mRotateAccel = sead::Mathf::abs(speed);
}

// NON_MATCHING: The target stays in a floating-point register across the signal and VFR calls
// instead of moving through an integer register, changing the spills and comparison scheduling.
void DungeonRotateBase::updateRotateSpeed() {
    const f32 target = getControlledRotateSpeed();
    sead::Mathf::chase(&mCurrentRotateSpeed, target,
                       mRotateAccel * ksys::VFR::instance()->getDeltaFrame());
}

void DungeonRotateBase::loadParams_() {
    getStaticParam(&mRotateAxisIndex_s, "RotateAxisIndex");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mRemainsPartType_m, "RemainsPartType");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
    getMapUnitParam(&mVelocityControlRate_m, "VelocityControlRate");
    getMapUnitParam(&mAngleVelocityControlAccelDeg_m, "AngleVelocityControlAccelDeg");
}

void DungeonRotateBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
