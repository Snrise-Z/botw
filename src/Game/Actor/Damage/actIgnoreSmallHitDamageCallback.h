#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A damage callback that reduces small hits to a token amount of damage.
class IgnoreSmallHitDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreSmallHitDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /// Whether the small-hit checks are skipped.
    bool mIgnoreSmallHit = false;
};
KSYS_CHECK_SIZE_NX150(IgnoreSmallHitDamageCallback, 0x28);

}  // namespace uking::act
