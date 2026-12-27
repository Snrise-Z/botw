#include "Game/Actor/Query/queryCheckReceiveTerrorLevel.h"
#include <evfl/Query.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::query {

CheckReceiveTerrorLevel::CheckReceiveTerrorLevel(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckReceiveTerrorLevel::~CheckReceiveTerrorLevel() = default;

// NON_MATCHING: on a null sense sensor, the compiler returns the zero already in the result
// register instead of branching to the shared block that sets it to zero.
int CheckReceiveTerrorLevel::doQuery() {
    auto* awareness = mActor->getAwareness();
    if (!awareness || !awareness->mSenseSensor)
        return 0;

    const auto& pool = awareness->mSenseSensor->getSourcePool();
    if (pool.getNumSources() <= 0)
        return 0;

    if (const auto* source = pool.getSource(0)) {
        const s32 level = s32(source->getTerrorLevel());
        if (level >= 0 && level < 6)
            return level;
    }
    return 0;
}

void CheckReceiveTerrorLevel::loadParams(const evfl::QueryArg& arg) {}

void CheckReceiveTerrorLevel::loadParams() {}

}  // namespace uking::query
