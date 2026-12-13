#include "Game/Actor/Query/queryCheckPlayerHellType.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::query {

CheckPlayerHellType::CheckPlayerHellType(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPlayerHellType::~CheckPlayerHellType() = default;

int CheckPlayerHellType::doQuery() {
    auto* player = act::PlayerInfo::instance()->getPlayer();
    if (!player)
        return 0;

    return *mPlayerHellType == player->mHellType;
}

void CheckPlayerHellType::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerHellType");
}

void CheckPlayerHellType::loadParams() {
    getDynamicParam(&mPlayerHellType, "PlayerHellType");
}

}  // namespace uking::query
