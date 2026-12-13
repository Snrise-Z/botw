#include "Game/Actor/Query/queryIsAwakened.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"

namespace uking::query {

IsAwakened::IsAwakened(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsAwakened::~IsAwakened() = default;

// NON_MATCHING: codegen only; the flag bit is extracted into the result instead of branched.
int IsAwakened::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 0;

    if (npc->mFlags & 0x100000)
        return 1;
    return 0;
}

void IsAwakened::loadParams(const evfl::QueryArg& arg) {}

void IsAwakened::loadParams() {}

}  // namespace uking::query
