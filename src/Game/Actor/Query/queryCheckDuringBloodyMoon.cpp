#include "Game/Actor/Query/queryCheckDuringBloodyMoon.h"
#include <evfl/Query.h>
#include "KingSystem/World/worldManager.h"

namespace uking::query {

CheckDuringBloodyMoon::CheckDuringBloodyMoon(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckDuringBloodyMoon::~CheckDuringBloodyMoon() = default;

// NON_MATCHING: the time manager's index-zero bounds check is not eliminated and the env manager
// bounds check uses the equivalent "less than 7" form; semantically identical.
int CheckDuringBloodyMoon::doQuery() {
    auto* mgr = ksys::world::Manager::instance();
    auto* env = mgr->getEnvMgr();
    auto* time = mgr->getTimeMgr();

    if (time->getTime() >= ksys::world::timeToFloat(21, 0) && env->isBloodMoonNight())
        return true;

    return time->getTime() < ksys::world::timeToFloat(1, 0) && time->wasBloodyDay();
}

void CheckDuringBloodyMoon::loadParams(const evfl::QueryArg& arg) {}

void CheckDuringBloodyMoon::loadParams() {}

}  // namespace uking::query
