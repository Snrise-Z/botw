#include "Game/Actor/Query/queryCheckRoad.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/NPC/actTravelerRouteMover.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::query {

CheckRoad::CheckRoad(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckRoad::~CheckRoad() = default;

int CheckRoad::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 0;

    auto* mover = npc->mTravelerRouteMover;
    if (!mover || !mover->hasRail())
        return 0;

    const auto* route = mover->getStartRoute();
    if (!route)
        return 0;

    sead::SafeString route_id = sead::SafeString::cEmptyString;
    if (route->getRouteId())
        route_id = route->getRouteId();
    return route_id == mRoadId;
}

void CheckRoad::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "RoadId");
}

void CheckRoad::loadParams() {
    getDynamicParam(&mRoadId, "RoadId");
}

}  // namespace uking::query
