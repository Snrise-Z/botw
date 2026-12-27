#include "Game/Actor/Query/queryCheckResultOfNPCConflict.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"

namespace uking::query {

CheckResultOfNPCConflict::CheckResultOfNPCConflict(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckResultOfNPCConflict::~CheckResultOfNPCConflict() = default;

// NON_MATCHING: the compiler saves the type check result and loads the fallback value 3
// before testing it, then reuses that value for out-of-range states.
int CheckResultOfNPCConflict::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 3;

    return npc->mState < 3 ? npc->mState : 3;
}

void CheckResultOfNPCConflict::loadParams(const evfl::QueryArg& arg) {}

void CheckResultOfNPCConflict::loadParams() {}

}  // namespace uking::query
