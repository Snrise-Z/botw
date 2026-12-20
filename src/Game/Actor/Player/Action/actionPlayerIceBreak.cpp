#include "Game/Actor/Player/Action/actionPlayerIceBreak.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerIceBreak::PlayerIceBreak(const InitArg& arg) : PlayerAction(arg) {}

void PlayerIceBreak::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool is_squatting = static_cast<uking::act::Player*>(mActor)->isSquatting();

    PlayerAction::enter_(params);

    if (is_squatting)
        static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x4;

    if (static_cast<uking::act::Player*>(mActor)->isSquatting()) {
        if (auto* controller = static_cast<uking::act::Player*>(mActor)->getCharacterController())
            controller->setForm(static_cast<uking::act::Player*>(mActor)->mCrouchingFormIndex);
        static_cast<uking::act::Player*>(mActor)->getAwarenessSourceHolder()->getSource()->setFlag(
            0, true);
    }

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("FreezeBreak", true, -1.0f);
}

void PlayerIceBreak::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->actionCommon();
    checkASFinishedOrHoldEvent();
}

void PlayerIceBreak::leave_() {
    if (!static_cast<uking::act::Player*>(mActor)->isSquatting())
        return;

    static_cast<uking::act::Player*>(mActor)->stopUpperBodyAS(true);
    if (auto* controller = static_cast<uking::act::Player*>(mActor)->getCharacterController())
        controller->setForm(static_cast<uking::act::Player*>(mActor)->mStandingFormIndex);
    static_cast<uking::act::Player*>(mActor)->getAwarenessSourceHolder()->getSource()->setFlag(
        0, false);
}

bool PlayerIceBreak::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
