#include "Game/Actor/Query/queryCheckPlayerFastFadeDead.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::query {

CheckPlayerFastFadeDead::CheckPlayerFastFadeDead(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPlayerFastFadeDead::~CheckPlayerFastFadeDead() = default;

int CheckPlayerFastFadeDead::doQuery() {
    auto* info = act::PlayerInfo::instance();
    if (!info)
        return 0;

    auto* player = info->getPlayer();
    if (!player)
        return 0;

    return (player->mPlayerFlags >> 30) & 1;
}

void CheckPlayerFastFadeDead::loadParams(const evfl::QueryArg& arg) {}

void CheckPlayerFastFadeDead::loadParams() {}

}  // namespace uking::query
