#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class Flint;

/// Damage callback registered by the Flint action; cancels the damage unless the strike hit metal.
class FlintDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(FlintDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;

    Flint* mOwner{};
};
KSYS_CHECK_SIZE_NX150(FlintDamageCallback, 0x30);

}  // namespace uking::action
