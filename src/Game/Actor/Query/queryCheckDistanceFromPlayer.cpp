#include "Game/Actor/Query/queryCheckDistanceFromPlayer.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

CheckDistanceFromPlayer::CheckDistanceFromPlayer(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckDistanceFromPlayer::~CheckDistanceFromPlayer() = default;

int CheckDistanceFromPlayer::doQuery() {
    if (!mActor)
        return false;

    const float border = *mBorder;
    const sead::Vector3f& actor_pos = mActor->getMtx().getTranslation();

    sead::Vector3f player_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        if (!accessor.hasProc())
            return false;

        player_pos = accessor.getActorMtx().getTranslation();
    }

    const float dx = actor_pos.x - player_pos.x;
    const float dy = actor_pos.y - player_pos.y;
    const float dz = actor_pos.z - player_pos.z;
    const float dist_sq = dx * dx + dy * dy + dz * dz;
    const float border_sq = border * border;
    return !(dist_sq < border_sq);
}

void CheckDistanceFromPlayer::loadParams(const evfl::QueryArg& arg) {
    loadFloat(arg.param_accessor, "Border");
}

void CheckDistanceFromPlayer::loadParams() {
    getDynamicParam(&mBorder, "Border");
}

}  // namespace uking::query
