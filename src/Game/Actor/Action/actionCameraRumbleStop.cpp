#include "Game/Actor/Action/actionCameraRumbleStop.h"

#include "KingSystem/System/Vibration.h"

namespace uking::action {

CameraRumbleStop::CameraRumbleStop(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool CameraRumbleStop::oneShot_() {
    const s32 id = *mCamVibId_a;
    if (id != -1) {
        *mCamVibId_a = -1;
        if (auto* vibration = ksys::Vibration::instance())
            vibration->stop(id);
    }
    return true;
}

void CameraRumbleStop::loadParams_() {
    getAITreeVariable(&mCamVibId_a, "CamVibId");
}

}  // namespace uking::action
