#include "Game/Actor/Action/actionCameraRumbleLoop.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Vibration.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

CameraRumbleLoop::CameraRumbleLoop(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void CameraRumbleLoop::enter_(ksys::act::ai::InlineParamPack* params) {
    setFinished();

    auto* actor = mActor;
    if (!actor)
        return;

    const s32 id = *mCamVibId_a;
    if (id != -1) {
        *mCamVibId_a = -1;
        if (auto* vibration = ksys::Vibration::instance())
            vibration->stop(id);
    }

    if (auto* vibration = ksys::Vibration::instance()) {
        const s32 pattern = *mPattern_d;
        const f32 power = *mPower_d;
        const ksys::Vibration::Request request{
            pattern,
            sead::Vector3f::zero,
            static_cast<u8>(ksys::Vibration::cFlagSkipCountCheck |
                            ksys::Vibration::cFlagSkipRangeCheck),
            &actor->getMessageTransceiver(),
            *mSideways_d ? sead::Vector3f::ex : sead::Vector3f::ey,
            1,
            power,
            100.0f};
        vibration->start(request);
    }
}

bool CameraRumbleLoop::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference; clang assumes
    // references are never null and would elide the check. Reading the pointer through an empty
    // asm block defeats that assumption.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getType().value != cVibrationIdMessageType)
        return false;

    if (auto* id = static_cast<s32*>(msg->getUserData()))
        *mCamVibId_a = *id;

    return true;
}

void CameraRumbleLoop::loadParams_() {
    getDynamicParam_2(&mPattern_d, "Pattern");
    getDynamicParam_2(&mPower_d, "Power");
    getDynamicParam_2(&mSideways_d, "Sideways");
    getAITreeVariable(&mCamVibId_a, "CamVibId");
}

void CameraRumbleLoop::onPreDelete() {
    const s32 id = *mCamVibId_a;
    if (id != -1) {
        *mCamVibId_a = -1;
        if (auto* vibration = ksys::Vibration::instance())
            vibration->stop(id);
    }
}

bool CameraRumbleLoop::hasPreDeleteCb() {
    return true;
}

}  // namespace uking::action
