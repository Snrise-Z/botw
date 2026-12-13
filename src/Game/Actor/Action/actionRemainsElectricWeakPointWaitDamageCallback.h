#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Damage callback that reacts to damage dealt to the electric relic weak point.
class RemainsElectricWeakPointWaitDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(RemainsElectricWeakPointWaitDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;
};
KSYS_CHECK_SIZE_NX150(RemainsElectricWeakPointWaitDamageCallback, 0x28);

}  // namespace uking::action
