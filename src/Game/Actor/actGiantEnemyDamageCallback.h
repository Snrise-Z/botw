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

    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;

    /* 0x28 */ ksys::phys::MaterialMask mMaterialMask;
};
KSYS_CHECK_SIZE_NX150(GiantEnemyDamageCallback, 0x40);

}  // namespace uking::act
