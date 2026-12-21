#include "Game/Actor/Player/Action/actionPlayerControl.h"

#include "Game/Actor/Player/actPlayer.h"

namespace uking::action {

PlayerControl::PlayerControl(const InitArg& arg) : PlayerAction(arg) {}

void PlayerControl::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x2000000;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x1;
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
}

void PlayerControl::leave_() {}

void PlayerControl::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

bool PlayerControl::isChangeable() const {
    return true;
}

}  // namespace uking::action
