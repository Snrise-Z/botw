#include "Game/Actor/Query/queryIsAwakened.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"

namespace uking::query {

IsAwakened::IsAwakened(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsAwakened::~IsAwakened() = default;

// NON_MATCHING: codegen only — the cast preamble is identical; clang folds the final flag test
// into a bit-extraction that produces the result directly, whereas the original keeps a
// conditional branch into separate true/false return blocks. The tested flag and the result are
// the same.
int IsAwakened::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 0;

    if (npc->_fea & 0x10)
        return 1;
    return 0;
}

void IsAwakened::loadParams(const evfl::QueryArg& arg) {}

void IsAwakened::loadParams() {}

}  // namespace uking::query
