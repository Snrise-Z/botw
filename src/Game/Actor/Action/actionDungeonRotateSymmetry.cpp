#include "Game/Actor/Action/actionDungeonRotateSymmetry.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndEnvSoundChannel.h"

namespace uking::action {

DungeonRotateSymmetry::DungeonRotateSymmetry(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DungeonRotateSymmetry::~DungeonRotateSymmetry() {
    if (mRotateHandle) {
        delete mRotateHandle;
        mRotateHandle = nullptr;
    }
}

bool DungeonRotateSymmetry::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DungeonRotateSymmetry::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void DungeonRotateSymmetry::leave_() {
    if (mRotateHandle)
        ksys::snd::env::fadeChannel(*mRotateHandle);
}

void DungeonRotateSymmetry::applyParams() {
    mFieldBodyGroup = mActor->getFieldBodyGroup();
    mRotateSpeed = sead::Mathf::deg2rad(*mTiltAngularSpeed_m);
}

void DungeonRotateSymmetry::loadParams_() {
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mRemainsPartType_m, "RemainsPartType");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
    getMapUnitParam(&mInitDgnRotRad_m, "InitDgnRotRad");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
}

void DungeonRotateSymmetry::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
