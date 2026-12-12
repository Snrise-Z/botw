#include "Game/Actor/Query/queryCheckExtraLifeOfPlayer.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

CheckExtraLifeOfPlayer::CheckExtraLifeOfPlayer(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckExtraLifeOfPlayer::~CheckExtraLifeOfPlayer() = default;

int CheckExtraLifeOfPlayer::doQuery() {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return 0;

    if (act::PlayerBase::getExtraLife(accessor) > *mThreshold)
        return 2;
    return act::PlayerBase::getExtraLife(accessor) >= *mThreshold;
}

void CheckExtraLifeOfPlayer::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

void CheckExtraLifeOfPlayer::loadParams() {
    getDynamicParam(&mThreshold, "Threshold");
}

}  // namespace uking::query
