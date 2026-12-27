#include "Game/Actor/Query/queryIsWeaponDrawn.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"

namespace uking::query {

IsWeaponDrawn::IsWeaponDrawn(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsWeaponDrawn::~IsWeaponDrawn() = default;

int IsWeaponDrawn::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 0;

    return !npc->getWeapons()->isWeaponActive(0);
}

void IsWeaponDrawn::loadParams(const evfl::QueryArg& arg) {}

void IsWeaponDrawn::loadParams() {}

}  // namespace uking::query
