#include "Game/Actor/Query/queryCheckDeadlyQuestEscapeTiming.h"
#include <evfl/Query.h>
#include "Game/Actor/Query/queryUtil.h"

namespace uking::query {

CheckDeadlyQuestEscapeTiming::CheckDeadlyQuestEscapeTiming(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckDeadlyQuestEscapeTiming::~CheckDeadlyQuestEscapeTiming() = default;

int CheckDeadlyQuestEscapeTiming::doQuery() {
    return hasEscapedOneHitObliteratorQuest(true);
}

void CheckDeadlyQuestEscapeTiming::loadParams(const evfl::QueryArg& arg) {}

void CheckDeadlyQuestEscapeTiming::loadParams() {}

}  // namespace uking::query
