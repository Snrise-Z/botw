#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage callback that turns reactions below the configured ReactionID into a plain "no action"
/// reaction.
class UnderSelectedReactionNoActionDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(UnderSelectedReactionNoActionDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;

    /// Reaction types below this value are replaced by reaction 2 (no action).
    /* 0x24 */ s32 mReactionId;
};
KSYS_CHECK_SIZE_NX150(UnderSelectedReactionNoActionDamageCallback, 0x28);

}  // namespace uking::act
