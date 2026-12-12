#include "Game/Actor/Query/queryCheckPlayerTemperatureCondition.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

CheckPlayerTemperatureCondition::CheckPlayerTemperatureCondition(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckPlayerTemperatureCondition::~CheckPlayerTemperatureCondition() = default;

int CheckPlayerTemperatureCondition::doQuery() {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return 1;

    if (act::checkActorElementState(accessor, 0))
        return 0;

    return act::checkActorElementState(accessor, 1) ? 2 : 1;
}

void CheckPlayerTemperatureCondition::loadParams(const evfl::QueryArg& arg) {}

void CheckPlayerTemperatureCondition::loadParams() {}

}  // namespace uking::query
