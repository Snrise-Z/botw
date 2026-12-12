#include "Game/Actor/Query/queryCheckElapsedTimeOfMiniGame.h"
#include <evfl/Query.h>
#include "Game/EventMgrMiniGame.h"

namespace uking::query {

CheckElapsedTimeOfMiniGame::CheckElapsedTimeOfMiniGame(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckElapsedTimeOfMiniGame::~CheckElapsedTimeOfMiniGame() = default;

int CheckElapsedTimeOfMiniGame::doQuery() {
    auto* mini_game = EventMgrMiniGame::instance();
    if (!mini_game)
        return 0;

    const s32 minutes = mini_game->getTimerMs() / 60000;
    const s32 seconds = mini_game->getTimerMs() / 1000 % 60;
    return minutes * 60 + seconds >= *mThreshold;
}

void CheckElapsedTimeOfMiniGame::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Threshold");
}

void CheckElapsedTimeOfMiniGame::loadParams() {
    getDynamicParam(&mThreshold, "Threshold");
}

}  // namespace uking::query
