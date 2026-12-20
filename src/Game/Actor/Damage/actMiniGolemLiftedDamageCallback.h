#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage callback for a mini golem that is being carried; while the golem is alive and the
/// damage manager has not yet processed the hit, it cancels the damage.
class MiniGolemLiftedDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(MiniGolemLiftedDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /// The actor that owns this callback.
    /* 0x28 */ ksys::act::Actor* mOwner{};
};
KSYS_CHECK_SIZE_NX150(MiniGolemLiftedDamageCallback, 0x30);

}  // namespace uking::act
