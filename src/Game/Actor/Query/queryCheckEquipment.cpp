#include "Game/Actor/Query/queryCheckEquipment.h"

#include <evfl/Query.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actActorSystem.h"

namespace uking::query {

CheckEquipment::CheckEquipment(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckEquipment::~CheckEquipment() = default;

// NON_MATCHING: clang keeps the three FixedSafeString temporaries and the stack frame in different
// slots and saves an extra callee-saved register; the equipment names compared are identical.
int CheckEquipment::doQuery() {
    auto* actor_system = ksys::act::ActorSystem::instance();
    if (!actor_system)
        return 0;

    auto* player = actor_system->getPlayerIPlayer();
    if (!player)
        return 0;

    {
        sead::FixedSafeString<64> name;
        player->getSwordNameOrDefault(&name);
        if (name == mEquipItemName)
            return 1;
    }
    {
        sead::FixedSafeString<64> name;
        player->getShieldNameOrDefault(&name);
        if (name == mEquipItemName)
            return 1;
    }
    {
        sead::FixedSafeString<64> name;
        player->getBowNameOrDefault(&name);
        if (name == mEquipItemName)
            return 1;
    }

    return 0;
}

void CheckEquipment::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "EquipItemName");
}

void CheckEquipment::loadParams() {
    getDynamicParam(&mEquipItemName, "EquipItemName");
}

}  // namespace uking::query
