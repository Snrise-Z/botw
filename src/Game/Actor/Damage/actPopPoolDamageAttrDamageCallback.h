#pragma once

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class PopPoolDamageAttrDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(PopPoolDamageAttrDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    s32 mAttrForSmall = -1;
    s32 mAttrForFinish = -1;
};
KSYS_CHECK_SIZE_NX150(PopPoolDamageAttrDamageCallback, 0x30);

}  // namespace uking::act
