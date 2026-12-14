#include "Game/Actor/Damage/actBlowOffDamageCallback.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageMgr.h"

namespace uking::act {

void BlowOffDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    auto* mgr = sead::DynamicCast<DamageMgr>(mDamageManager);
    if (!mgr)
        return;

    // Bit 0x20 of the damage flags is set when the attack has the blow-off attribute.
    if (!(mgr->mDamageFlags & 0x20))
        return;

    if (*a5 == 3)
        *a5 = 0x16;
}

}  // namespace uking::act
