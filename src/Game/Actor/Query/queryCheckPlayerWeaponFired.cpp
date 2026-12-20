#include "Game/Actor/Query/queryCheckPlayerWeaponFired.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::query {

CheckPlayerWeaponFired::CheckPlayerWeaponFired(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPlayerWeaponFired::~CheckPlayerWeaponFired() = default;

// NON_MATCHING: the equality checks on the fire type are lowered in a different order (the zero
// case is tested first), so the branch layout differs although the logic is identical.
int CheckPlayerWeaponFired::doQuery() {
    auto* weapon = ksys::act::ActorSystem::instance()->getPlayerIPlayer()->getEquippedSword();
    if (!weapon)
        return 0;

    auto* chemical = weapon->getChemicalStuff();
    if (!chemical)
        return 0;

    const s32 fire_type = *mCheckFireType;
    if (fire_type == 2) {
        if (chemical->mElementState != ksys::act::ElementState::Burning)
            return 0;
        return (chemical->mFlags >> 20) & 1;
    } else if (fire_type == 1 || fire_type == 0) {
        return chemical->mElementState == ksys::act::ElementState::Burning;
    }

    return 0;
}

void CheckPlayerWeaponFired::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckFireType");
}

void CheckPlayerWeaponFired::loadParams() {
    getDynamicParam(&mCheckFireType, "CheckFireType");
}

}  // namespace uking::query
