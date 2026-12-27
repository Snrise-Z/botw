#include "Game/Actor/AI/behaviorCameraTalkFlag.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::behavior {

CameraTalkFlag::CameraTalkFlag(const InitArg& arg) : Behavior(arg) {}

void CameraTalkFlag::enter() {
    if (!mActor)
        return;
    if (auto* camera = sead::DynamicCast<act::Camera>(mActor))
        act::setCameraStateFlags(&camera->getSnapshotState().mStateFlags, 0x20);
}

void CameraTalkFlag::leave() {
    if (!mActor)
        return;
    if (auto* camera = sead::DynamicCast<act::Camera>(mActor))
        act::clearCameraStateFlags(&camera->getSnapshotState().mStateFlags, 0x20);
}

}  // namespace uking::behavior
