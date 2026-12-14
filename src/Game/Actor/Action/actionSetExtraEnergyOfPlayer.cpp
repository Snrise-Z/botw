#include "Game/Actor/Action/actionSetExtraEnergyOfPlayer.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

SetExtraEnergyOfPlayer::SetExtraEnergyOfPlayer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetExtraEnergyOfPlayer::~SetExtraEnergyOfPlayer() = default;

bool SetExtraEnergyOfPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetExtraEnergyOfPlayer::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return true;

    uking::ui::setPendingExtraEnergy(
        static_cast<f32>(uking::act::PlayerBase::getExtraEnergy(accessor)));

    f32 energy = 0.0f;
    if (*mProcessingMode_d == 1)
        energy = static_cast<f32>(uking::act::PlayerBase::getExtraEnergy(accessor));

    uking::act::PlayerBase::setExtraEnergy(accessor, energy + static_cast<f32>(*mValue_d) * 200.0f);
    uking::act::PlayerBase::clearStatusEffectsMaybe(accessor);
    uking::act::PlayerBase::refillStaminaIfEventActiveMaybe(accessor);
    return true;
}

void SetExtraEnergyOfPlayer::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mProcessingMode_d, "ProcessingMode");
}

}  // namespace uking::action
