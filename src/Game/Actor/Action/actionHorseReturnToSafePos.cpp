#include "Game/Actor/Action/actionHorseReturnToSafePos.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

HorseReturnToSafePos::HorseReturnToSafePos(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseReturnToSafePos::~HorseReturnToSafePos() = default;

bool HorseReturnToSafePos::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseReturnToSafePos::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mASName_s.isEmpty()) {
        if (auto* rideable = mActor->getRideable()) {
            rideable->mASController.requestAS(mASName_s, false);
            act::disableRideAttentionClients(&rideable->mProcLink);
            rideable->mProcLink.mRideState = 0x200;
        }
    }
    mHiddenTimer = -1.0f;
    mFirstFrame = true;
}

bool HorseReturnToSafePos::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != 0x03000010)
        return false;

    mHiddenTimer = 0.0f;
    return true;
}

void HorseReturnToSafePos::leave_() {
    ksys::act::ai::Action::leave_();
}

void HorseReturnToSafePos::loadParams_() {
    getStaticParam(&mStartFadeOutFrame_s, "StartFadeOutFrame");
    getStaticParam(&mHiddenFrames_s, "HiddenFrames");
    getStaticParam(&mASName_s, "ASName");
}

void HorseReturnToSafePos::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
