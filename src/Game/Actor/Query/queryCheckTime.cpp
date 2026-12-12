#include "Game/Actor/Query/queryCheckTime.h"
#include <evfl/Query.h>
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldTimeMgr.h"

namespace uking::query {

CheckTime::CheckTime(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckTime::~CheckTime() = default;

int CheckTime::doQuery() {
    auto* wm = ksys::world::Manager::instance();
    if (!wm)
        return 0;

    const s32 hour = *mHour;
    const s32 minute = *mMinute;

    if (mConditionType == "ge") {
        if (hour < wm->getTimeMgr()->getHour())
            return 1;
        if (hour == wm->getTimeMgr()->getHour())
            return minute <= wm->getTimeMgr()->getMinute();
        return 0;
    }

    if (mConditionType == "le") {
        if (wm->getTimeMgr()->getHour() < hour)
            return 1;
        if (wm->getTimeMgr()->getHour() == hour)
            return wm->getTimeMgr()->getMinute() <= minute;
        return 0;
    }

    return 0;
}

void CheckTime::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Hour");
    loadInt(arg.param_accessor, "Minute");
    loadString(arg.param_accessor, "ConditionType");
}

void CheckTime::loadParams() {
    getDynamicParam(&mHour, "Hour");
    getDynamicParam(&mMinute, "Minute");
    getDynamicParam(&mConditionType, "ConditionType");
}

}  // namespace uking::query
