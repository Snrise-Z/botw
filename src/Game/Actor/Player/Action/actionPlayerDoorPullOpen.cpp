#include "Game/Actor/Player/Action/actionPlayerDoorPullOpen.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerDoorPullOpen::PlayerDoorPullOpen(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDoorPullOpen::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DoorPullOpen", true,
                                                                        -1.0f);
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
}

void PlayerDoorPullOpen::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (mActor->getASList()->isASFinished(0, 0))
        setFinished();
}

void PlayerDoorPullOpen::leave_() {}

bool PlayerDoorPullOpen::isChangeable() const {
    return false;
}

}  // namespace uking::action
