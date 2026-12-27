#include "Game/Actor/AI/behaviorPlayerSlipXLinkEventBehavior.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

PlayerSlipXLinkEventBehavior::PlayerSlipXLinkEventBehavior(const InitArg& arg) : Behavior(arg) {}

PlayerSlipXLinkEventBehavior::~PlayerSlipXLinkEventBehavior() = default;

bool PlayerSlipXLinkEventBehavior::init_(sead::Heap* heap) {
    return true;
}

void PlayerSlipXLinkEventBehavior::enter() {
    mContactFrames = 0;
    mNoContactFrames = 0;
    mRolling = false;
}

void PlayerSlipXLinkEventBehavior::leave() {
    constexpr u32 cAngularSpeedProperty = 27;
    constexpr u32 cLinearSpeedProperty = 28;
    mActor->setXLinkPropertyValue(cAngularSpeedProperty, 0.0f, false);
    mActor->setXLinkPropertyValue(cLinearSpeedProperty, 0.0f, false);
}

void PlayerSlipXLinkEventBehavior::loadParams() {}

}  // namespace uking::behavior
