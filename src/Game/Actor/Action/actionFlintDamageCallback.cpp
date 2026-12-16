#include "Game/Actor/Action/actionFlintDamageCallback.h"

#include "Game/Actor/Action/actionFlint.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

void FlintDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    // No damage type was calculated for this attack.
    if (static_cast<s32>(*a5) == -1)
        return;

    auto* mgr = uking::act::getDamageMgrDerived(mOwner->getActor());
    if (!mgr)
        return;

    // Instant-kill damage (0x1e) is never cancelled.
    if (mgr->getDamageType() == 0x1e)
        return;

    const auto* mask = mgr->getAttackOtherMaterialMask();
    if (!mask)
        return;

    if (static_cast<s32>(mask->getMaterial()) != static_cast<s32>(ksys::phys::Material::Metal))
        *a1 = 0;
}

}  // namespace uking::action
