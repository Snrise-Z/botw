#include "Game/Actor/Action/actionCameraRumbleStopWithDamping.h"

#include "KingSystem/System/Vibration.h"

namespace uking::action {

CameraRumbleStopWithDamping::CameraRumbleStopWithDamping(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

bool CameraRumbleStopWithDamping::oneShot_() {
    const s32 id = *mCamVibId_a;
    if (id != -1) {
        *mCamVibId_a = -1;
        if (auto* vibration = ksys::Vibration::instance())
            vibration->setStrength(id, *mDampingTime_d);
    }
    return true;
}

void CameraRumbleStopWithDamping::loadParams_() {
    getDynamicParam_2(&mDampingTime_d, "DampingTime");
    getAITreeVariable(&mCamVibId_a, "CamVibId");
}

}  // namespace uking::action
