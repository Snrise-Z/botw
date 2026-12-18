#include "Game/Actor/Camera/AI/aiCameraGameRoot.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"

namespace uking::ai {

CameraGameRoot::CameraGameRoot(const InitArg& arg) : CameraAI(arg) {}

void CameraGameRoot::calcImpl_() {
    auto* camera = uking::act::getCamera(this);
    if (!camera)
        return;

    if (uking::act::testFlags32None_0(&camera->getSnapshotState().mStateFlags, 1))
        return;

    if (getCurrentChild())
        return;

    changeChild("ルートAI", nullptr);
}

}  // namespace uking::ai
