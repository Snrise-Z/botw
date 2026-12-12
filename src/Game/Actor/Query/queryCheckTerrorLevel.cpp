#include "Game/Actor/Query/queryCheckTerrorLevel.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"

namespace uking::query {

CheckTerrorLevel::CheckTerrorLevel(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckTerrorLevel::~CheckTerrorLevel() = default;

int CheckTerrorLevel::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 0;

    return npc->mTerrorLevel;
}

void CheckTerrorLevel::loadParams(const evfl::QueryArg& arg) {}

void CheckTerrorLevel::loadParams() {}

}  // namespace uking::query
