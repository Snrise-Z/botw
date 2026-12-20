#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage callback that makes the actor accept only bomb damage: any other hit is turned into a
/// plain reaction. Whether an attack goes through is decided by the damage flag that the AI
/// toggles with IsThroughEffectiveDamage, and IsThroughDieAttribute keeps the special reactions
/// from being replaced.
class AcceptOnlyBombDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AcceptOnlyBombDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /// Whether attacks flagged as effective damage are allowed through.
    bool mIsThroughEffectiveDamage = false;
    /// Whether the special damage types at and above 0x1d are left untouched.
    bool mIsThroughDieAttribute = false;
};
KSYS_CHECK_SIZE_NX150(AcceptOnlyBombDamageCallback, 0x28);

}  // namespace uking::act
