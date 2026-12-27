#include "Game/Actor/Player/Action/actionPlayerLadderDownEnd.h"
#include <math/seadVector.h>
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerLadderDownEnd::PlayerLadderDownEnd(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLadderDownEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerLadderDownEnd::leave_() {
    if (auto* controller = mActor->getCharacterController()) {
        controller->setMotionType(ksys::act::MotionType::InAir);
        controller->setVelocity(sead::Vector3f::zero);
    }
}

bool PlayerLadderDownEnd::isChangeable() const {
    return true;
}

void PlayerLadderDownEnd::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
