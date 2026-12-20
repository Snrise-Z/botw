#include "Game/Actor/Player/Action/actionPlayerSquatDamage.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSquatDamage::PlayerSquatDamage(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSquatDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 4;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x80000000;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("SquatDamage", true, -1.0f);

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    if (auto* controller = mActor->getCharacterController())
        controller->setForm(static_cast<uking::act::Player*>(mActor)->mCrouchingFormIndex);

    static_cast<uking::act::Player*>(mActor)->getAwarenessSourceHolder()->getSource()->setFlag(
        0, true);
}

void PlayerSquatDamage::calc_() {
    static_cast<uking::act::Player*>(mActor)->applyAnimDrivenVelocityToMove();
    checkASFinishedOrHoldEvent();
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

void PlayerSquatDamage::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setForm(static_cast<uking::act::Player*>(mActor)->mStandingFormIndex);

    static_cast<uking::act::Player*>(mActor)->getAwarenessSourceHolder()->getSource()->setFlag(
        0, false);
}

bool PlayerSquatDamage::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
