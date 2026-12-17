#include "Game/Actor/Damage/actUnderSelectedReactionNoActionDamageCallback.h"

namespace uking::act {

void UnderSelectedReactionNoActionDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                       u64 a6) {
    const s32 reaction_type = static_cast<s32>(*a5);

    // -1 means the reaction has already been cleared.
    if (reaction_type == -1)
        return;
    if (reaction_type >= mReactionId)
        return;

    *a5 = 2;
}

}  // namespace uking::act
