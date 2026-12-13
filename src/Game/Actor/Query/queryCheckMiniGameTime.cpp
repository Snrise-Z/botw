#include "Game/Actor/Query/queryCheckMiniGameTime.h"
#include <evfl/Query.h>
#include "Game/EventMgrMiniGame.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {
/// Builds the resource path of the event flow for the active event.
/// Declared here because evtManager.h is owned by another task and does not declare it yet.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* flow_path);
}  // namespace ksys::evt

namespace uking::query {

CheckMiniGameTime::CheckMiniGameTime(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckMiniGameTime::~CheckMiniGameTime() = default;

int CheckMiniGameTime::doQuery() {
    auto* mini_game = EventMgrMiniGame::instance();

    const s32 elapsed_ms = (*mMinute % 100) * 60000 + (*mSecond % 60) * 1000;
    switch (*mConditionType) {
    case 0:
        return mini_game->getTimerMs() > elapsed_ms;
    case 1:
        return mini_game->getTimerMs() >= elapsed_ms;
    case 2:
        return mini_game->getTimerMs() < elapsed_ms;
    case 3:
        return mini_game->getTimerMs() <= elapsed_ms;
    case 4:
        return mini_game->getTimerMs() == elapsed_ms;
    default:
        // The condition type is invalid. The active event's flow path is fetched for debugging.
        sead::FixedSafeString<128> event_name;
        sead::FixedSafeString<128> flow_path;
        ksys::evt::getActiveEventFlowPath(mActor, &event_name, &flow_path);
        sead::FixedSafeString<128> path;
        ksys::evt::getActiveEventFlowPath(mActor, &path);
        return false;
    }
}

void CheckMiniGameTime::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Minute");
    loadInt(arg.param_accessor, "Second");
    loadInt(arg.param_accessor, "ConditionType");
}

void CheckMiniGameTime::loadParams() {
    getDynamicParam(&mMinute, "Minute");
    getDynamicParam(&mSecond, "Second");
    getDynamicParam(&mConditionType, "ConditionType");
}

}  // namespace uking::query
