#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage callback that makes arrows pass through the actor: for through-arrow attacks the damage
/// is cleared and the reaction is removed.
class ThroughArrowDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(ThroughArrowDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;
};
KSYS_CHECK_SIZE_NX150(ThroughArrowDamageCallback, 0x28);

}  // namespace uking::act
