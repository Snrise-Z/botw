#include "Game/Actor/Damage/actAcceptOnlyBombDamageCallback.h"

namespace uking::act {

void AcceptOnlyBombDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    if (static_cast<s32>(*a5) < 3)
        return;

    // Leave the special reactions (e.g. dying from a specific attribute) alone.
    if (static_cast<s32>(*a5) >= 0x1d && mIsThroughDieAttribute)
        return;

    if (!mDamageManager)
        return;

    if (mIsThroughEffectiveDamage &&
        (mDamageManager->checkDamageFlags(1) || static_cast<s32>(*a5) == 0x16)) {
        *a5 = 0x15;
        return;
    }

    // Attacks that only push the actor around are not affected.
    if (*a4 == 4)
        return;

    *a5 = 2;
}

}  // namespace uking::act
