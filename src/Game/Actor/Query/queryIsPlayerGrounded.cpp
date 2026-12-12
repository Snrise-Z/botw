#include "Game/Actor/Query/queryIsPlayerGrounded.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

IsPlayerGrounded::IsPlayerGrounded(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsPlayerGrounded::~IsPlayerGrounded() = default;

int IsPlayerGrounded::doQuery() {
    bool cross_foot;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        cross_foot = act::PlayerBase::isBgCrossFoot(accessor);
    }
    if (!cross_foot)
        return 0;

    bool cross_slide_foot;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        cross_slide_foot = act::PlayerBase::isBgCrossSlideFoot(accessor);
    }
    if (cross_slide_foot)
        return 0;

    bool slope_sliding;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        slope_sliding = act::PlayerBase::isSlopeSliding(accessor);
    }
    return !slope_sliding;
}

void IsPlayerGrounded::loadParams(const evfl::QueryArg& arg) {}

void IsPlayerGrounded::loadParams() {}

}  // namespace uking::query
