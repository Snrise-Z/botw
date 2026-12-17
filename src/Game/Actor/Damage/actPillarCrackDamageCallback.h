#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Damage callback registered by the PillarCrack AI. It only lets attacks of a fixed damage type
/// with the required attack attributes through, and redirects the damage to the actor's life.
class PillarCrackDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(PillarCrackDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;

    // 0x28
    ksys::act::Actor* mActor{};
    // 0x30: the damage type that the callback reacts to.
    u32 mDamageType{};
    // 0x34: the attack attribute bits that the hitting attack must all have.
    u32 mAttackAttrMask{};
};
KSYS_CHECK_SIZE_NX150(PillarCrackDamageCallback, 0x38);

}  // namespace uking::act
