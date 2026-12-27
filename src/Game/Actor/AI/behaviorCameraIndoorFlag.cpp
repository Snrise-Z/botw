#include "Game/Actor/AI/behaviorCameraIndoorFlag.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::behavior {

CameraIndoorFlag::CameraIndoorFlag(const InitArg& arg) : Behavior(arg) {}

void CameraIndoorFlag::enter() {
    if (!mActor)
        return;
    if (auto* camera = sead::DynamicCast<act::Camera>(mActor))
        act::setCameraStateFlags(&camera->getSnapshotState().mStateFlags, 0x40);
}

void CameraIndoorFlag::leave() {
    if (!mActor)
        return;
    if (auto* camera = sead::DynamicCast<act::Camera>(mActor))
        act::clearCameraStateFlags(&camera->getSnapshotState().mStateFlags, 0x40);
}

}  // namespace uking::behavior
