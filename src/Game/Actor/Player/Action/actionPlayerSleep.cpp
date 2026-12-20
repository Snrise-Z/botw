#include "Game/Actor/Player/Action/actionPlayerSleep.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerSleep::PlayerSleep(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = 0.0f;
    player->mWaterFallClimbSpeed.prev_value = 0.0f;
}

void PlayerSleep::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();
    setFinished();
}

void PlayerSleep::leave_() {}

bool PlayerSleep::isChangeable() const {
    return false;
}

}  // namespace uking::action
