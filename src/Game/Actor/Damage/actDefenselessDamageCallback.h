#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A damage callback that strips the actor's defensive reaction (used while it is defenceless).
class DefenselessDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(DefenselessDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;
};
KSYS_CHECK_SIZE_NX150(DefenselessDamageCallback, 0x28);

}  // namespace uking::act
