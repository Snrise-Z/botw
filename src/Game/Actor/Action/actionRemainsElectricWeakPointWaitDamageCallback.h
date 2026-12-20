#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Damage callback that reacts to damage dealt to the electric relic weak point.
class RemainsElectricWeakPointWaitDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(RemainsElectricWeakPointWaitDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;
};
KSYS_CHECK_SIZE_NX150(RemainsElectricWeakPointWaitDamageCallback, 0x28);

}  // namespace uking::action
