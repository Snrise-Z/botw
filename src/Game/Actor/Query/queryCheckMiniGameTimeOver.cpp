#include "Game/Actor/Query/queryCheckMiniGameTimeOver.h"
#include <evfl/Query.h>
#include "Game/EventMgrMiniGame.h"

namespace uking::query {

CheckMiniGameTimeOver::CheckMiniGameTimeOver(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckMiniGameTimeOver::~CheckMiniGameTimeOver() = default;

int CheckMiniGameTimeOver::doQuery() {
    auto* mini_game = EventMgrMiniGame::instance();
    if (!mini_game)
        return 0;

    return mini_game->isFinished();
}

void CheckMiniGameTimeOver::loadParams(const evfl::QueryArg& arg) {}

void CheckMiniGameTimeOver::loadParams() {}

}  // namespace uking::query
