#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The damage callback that the giant registers with its damage manager. It owns a material mask
/// that is handed to the damage reaction info so that the giant's body reacts like its armour.
class GiantEnemyDamageCallback : public ksys::act::DamageCallback {
public:
    ~GiantEnemyDamageCallback() override = default;

    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /* 0x28 */ ksys::phys::MaterialMask mMaterialMask;
};
KSYS_CHECK_SIZE_NX150(GiantEnemyDamageCallback, 0x40);

}  // namespace uking::act
