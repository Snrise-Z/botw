#include "Game/Actor/Action/actionSetExtraLifeOfPlayer.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

SetExtraLifeOfPlayer::SetExtraLifeOfPlayer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetExtraLifeOfPlayer::~SetExtraLifeOfPlayer() = default;

bool SetExtraLifeOfPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetExtraLifeOfPlayer::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return true;

    s32 life = *mValue_d;
    if (*mProcessingMode_d == 1)
        life += uking::act::PlayerBase::getExtraLife(accessor);

    uking::act::PlayerBase::setExtraLife(accessor, static_cast<f32>(life));
    uking::act::PlayerBase::clearStatusEffectsMaybe(accessor);
    uking::act::PlayerBase::refillLifeIfEventActiveMaybe(accessor);
    uking::ui::resetHeartGaugeState();
    return true;
}

void SetExtraLifeOfPlayer::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mProcessingMode_d, "ProcessingMode");
}

}  // namespace uking::action
