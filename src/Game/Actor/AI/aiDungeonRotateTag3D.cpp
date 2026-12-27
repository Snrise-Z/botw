#include "Game/Actor/AI/aiDungeonRotateTag3D.h"

#include "KingSystem/Sound/sndEnvSoundChannel.h"

namespace uking::ai {

DungeonRotateTag3D::DungeonRotateTag3D(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonRotateTag3D::~DungeonRotateTag3D() {
    if (mRotateHandle) {
        delete mRotateHandle;
        mRotateHandle = nullptr;
    }
}

bool DungeonRotateTag3D::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonRotateTag3D::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DungeonRotateTag3D::leave_() {
    if (mRotateHandle)
        ksys::snd::env::fadeChannel(*mRotateHandle);
}

void DungeonRotateTag3D::onReturnToWait() {}

void DungeonRotateTag3D::loadParams_() {
    getStaticParam(&mTargetRad_s, "TargetRad");
    getMapUnitParam(&mCameraPattern_m, "CameraPattern");
    getMapUnitParam(&mRemainsPartType_m, "RemainsPartType");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
    getMapUnitParam(&mCameraPower_m, "CameraPower");
    getMapUnitParam(&mCameraRange_m, "CameraRange");
}

}  // namespace uking::ai
