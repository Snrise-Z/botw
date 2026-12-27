#pragma once

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class GuardianComponent;

class GuardianComponentDamageCallback : public ksys::act::DamageCallback {
public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /* 0x28 */ GuardianComponent* mComponent;
};
KSYS_CHECK_SIZE_NX150(GuardianComponentDamageCallback, 0x30);

}  // namespace uking::act
