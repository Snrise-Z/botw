#include "Game/Actor/Query/queryCheckRankOfEnemyAttackedNPC.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"

namespace uking::query {

CheckRankOfEnemyAttackedNPC::CheckRankOfEnemyAttackedNPC(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckRankOfEnemyAttackedNPC::~CheckRankOfEnemyAttackedNPC() = default;

int CheckRankOfEnemyAttackedNPC::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 0;

    const s32 rank = npc->mAttackingEnemyRank;
    return rank < 10 ? 0 : (rank < 20 ? 1 : 2);
}

void CheckRankOfEnemyAttackedNPC::loadParams(const evfl::QueryArg& arg) {}

void CheckRankOfEnemyAttackedNPC::loadParams() {}

}  // namespace uking::query
