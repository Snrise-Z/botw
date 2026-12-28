#include "Game/Actor/Damage/actPlayerDamageCallback.h"

#include "Game/Actor/Damage/actDamageMgrPlayer.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

void PlayerDamageCallback::call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                                u32* damage_type, u64 damage_info) {
    if (*damage_type != 12)
        return;

    auto* mgr = sead::DynamicCast<DamageMgrPlayer>(mDamageManager);
    if (!mgr)
        return;

    ksys::act::ActorLinkConstDataAccess attacker;
    if (ksys::act::acquireActor(mgr->getAttacker(), &attacker) &&
        attacker.getName() == "BeamosBeam")
        mgr->markHitByBeamosBeam();
}

}  // namespace uking::act
