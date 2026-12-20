#include "Game/Actor/Action/actionMsg2CameraResetInterpolate.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/actCameraActorHolder.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

Msg2CameraResetInterpolate::Msg2CameraResetInterpolate(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

void Msg2CameraResetInterpolate::loadParams_() {
    getDynamicParam_2(&mInterpolateParam_d, "InterpolateParam");
}

// NON_MATCHING: pure codegen; the MessageType temporary is placed in a different stack slot.
// All instructions and values are identical.
bool Msg2CameraResetInterpolate::oneShot_() {
    uking::act::Camera* camera = nullptr;
    uking::act::getCameraActorIfAccessSafeOut(&camera);

    if (camera) {
        auto* mgr = ksys::act::BaseProcMgr::instance();
        if (mgr && mgr->isAccessingProcSafe(camera, nullptr)) {
            f32* arg = nullptr;
            camera->getPerCoreMsgArgSlot(&arg);
            if (arg) {
                *arg = *mInterpolateParam_d;
                sendMessageMaybe(*camera->getMesTransceiverId(), ksys::MessageType(0x08800008),
                                 arg);
            }
        }
    }

    return true;
}

}  // namespace uking::action
