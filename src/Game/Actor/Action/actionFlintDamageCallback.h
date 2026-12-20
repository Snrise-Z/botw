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
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    Flint* mOwner{};
};
KSYS_CHECK_SIZE_NX150(FlintDamageCallback, 0x30);

}  // namespace uking::action
