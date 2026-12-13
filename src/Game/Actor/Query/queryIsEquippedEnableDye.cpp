#include "Game/Actor/Query/queryIsEquippedEnableDye.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

IsEquippedEnableDye::IsEquippedEnableDye(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsEquippedEnableDye::~IsEquippedEnableDye() = default;

int IsEquippedEnableDye::doQuery() {
    s32 num;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        num = act::PlayerBase::getNumEquippedDyeableArmorsMaybe(accessor);
    }

    switch (num) {
    case 0:
        return 2;
    case 3:
        return 0;
    default:
        return 1;
    }
}

void IsEquippedEnableDye::loadParams(const evfl::QueryArg& arg) {}

void IsEquippedEnableDye::loadParams() {}

}  // namespace uking::query
