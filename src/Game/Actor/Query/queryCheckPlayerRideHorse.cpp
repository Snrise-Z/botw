#include "Game/Actor/Query/queryCheckPlayerRideHorse.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::query {

CheckPlayerRideHorse::CheckPlayerRideHorse(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPlayerRideHorse::~CheckPlayerRideHorse() = default;

int CheckPlayerRideHorse::doQuery() {
    auto* info = act::PlayerInfo::instance();
    if (!info)
        return 0;

    auto* player = info->getPlayer();
    if (!player)
        return 0;

    return player->isRidingHorse();
}

void CheckPlayerRideHorse::loadParams(const evfl::QueryArg& arg) {}

void CheckPlayerRideHorse::loadParams() {}

}  // namespace uking::query
