#include "Game/Actor/Action/actionDemoApplyDamageForPlayer.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DemoApplyDamageForPlayer::DemoApplyDamageForPlayer(const InitArg& arg) : DemoApplyDamageBase(arg) {}

DemoApplyDamageForPlayer::~DemoApplyDamageForPlayer() = default;

bool DemoApplyDamageForPlayer::init_(sead::Heap* heap) {
    return DemoApplyDamageBase::init_(heap);
}

bool DemoApplyDamageForPlayer::oneShot_() {
    if (!DemoApplyDamageBase::oneShot_())
        return false;

    auto* player_info = uking::act::PlayerInfo::instance();
    if (!player_info)
        return false;

    auto* player = player_info->mPlayerActor;
    if (!player)
        return false;

    s32* life = mActor->getLife();
    const s32 life_value = life ? *life : 1;

    // The life above the base heart count is what the player has as extra life.
    if (life_value > static_cast<s32>(player_info->getMaxHeartValue()))
        player->setExtraLife(life_value - static_cast<s32>(player_info->getMaxHeartValue()));
    else
        player->setExtraLife(0);

    return true;
}

void DemoApplyDamageForPlayer::loadParams_() {
    DemoApplyDamageBase::loadParams_();
}

}  // namespace uking::action
