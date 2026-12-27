#include "Game/Actor/Player/Action/actionPlayerShock.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerShock::PlayerShock(const InitArg& arg) : PlayerAction(arg) {}

void PlayerShock::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DamageShock", true, -1.0f);
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->putAwayCurrentEquipment(false, false);
}

void PlayerShock::leave_() {}

bool PlayerShock::isChangeable() const {
    return false;
}

void PlayerShock::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    // The action ends as soon as the player is no longer being electrocuted.
    if (!static_cast<uking::act::Player*>(mActor)->mDamageStatus.isStatusActive(5))
        setFinished();
}

}  // namespace uking::action
