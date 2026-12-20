#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage callback that lets Link's sword damage through: when the attacked actor is in one of
/// the animation states in which it accepts a sword hit, the damage reaction is changed.
class AcceptLSwordDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AcceptLSwordDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;
};
KSYS_CHECK_SIZE_NX150(AcceptLSwordDamageCallback, 0x28);

}  // namespace uking::act
