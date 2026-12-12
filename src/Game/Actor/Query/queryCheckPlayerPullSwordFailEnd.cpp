#include "Game/Actor/Query/queryCheckPlayerPullSwordFailEnd.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

CheckPlayerPullSwordFailEnd::CheckPlayerPullSwordFailEnd(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckPlayerPullSwordFailEnd::~CheckPlayerPullSwordFailEnd() = default;

int CheckPlayerPullSwordFailEnd::doQuery() {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return 0;

    return !act::PlayerBase::isPullSwordFailingMaybe(accessor);
}

void CheckPlayerPullSwordFailEnd::loadParams(const evfl::QueryArg& arg) {}

void CheckPlayerPullSwordFailEnd::loadParams() {}

}  // namespace uking::query
