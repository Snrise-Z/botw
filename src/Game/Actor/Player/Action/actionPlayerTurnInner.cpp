#include "Game/Actor/Player/Action/actionPlayerTurnInner.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerTurnInner::PlayerTurnInner(const InitArg& arg) : PlayerAction(arg) {}

PlayerTurnInner::~PlayerTurnInner() = default;

bool PlayerTurnInner::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerTurnInner::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerTurnInner::leave_() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setSpeedScale(1.0f);
        cc->setAngularVelocity(sead::Vector3f::zero);
    }
}

bool PlayerTurnInner::isChangeable() const {
    return false;
}

void PlayerTurnInner::loadParams_() {}

void PlayerTurnInner::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
