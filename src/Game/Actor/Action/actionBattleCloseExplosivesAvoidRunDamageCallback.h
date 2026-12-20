#pragma once

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class BattleCloseExplosivesAvoidRun;

/// Damage callback that clears the damage when the damage source is farther away from the actor
/// than the action's DamageIgnoreDist.
class BattleCloseExplosivesAvoidRunDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(BattleCloseExplosivesAvoidRunDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    // 0x28
    BattleCloseExplosivesAvoidRun* mAction{};
};
KSYS_CHECK_SIZE_NX150(BattleCloseExplosivesAvoidRunDamageCallback, 0x30);

}  // namespace uking::action
