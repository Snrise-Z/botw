#include "Game/Actor/Query/queryCheckExtraEnergyOfPlayer.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

CheckExtraEnergyOfPlayer::CheckExtraEnergyOfPlayer(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckExtraEnergyOfPlayer::~CheckExtraEnergyOfPlayer() = default;

int CheckExtraEnergyOfPlayer::doQuery() {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return 0;

    // Extra energy is stored in raw units; 200 units make up one threshold step.
    const s32 energy = act::PlayerBase::getExtraEnergy(accessor);
    const s32 num = energy / 200 + (energy % 200 > 0);

    if (num > *mThreshold)
        return 2;
    if (num >= *mThreshold)
        return 1;
    return 0;
}

void CheckExtraEnergyOfPlayer::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

void CheckExtraEnergyOfPlayer::loadParams() {
    getDynamicParam(&mThreshold, "Threshold");
}

}  // namespace uking::query
