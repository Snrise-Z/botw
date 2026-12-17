#include "Game/Actor/Damage/actThroughArrowDamageCallback.h"

namespace uking::act {

void ThroughArrowDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    // 3 is the damage type used by arrows that pierce the target.
    if (*a4 != 3)
        return;

    *a5 = u32(-1);
    *a1 = 0;
}

}  // namespace uking::act
