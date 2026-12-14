#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/System/actMessageSenderWeaponHitNoDamage.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The damage manager used by NPC actors.
/// TODO: only the parts needed by the decompiled NPC code are modelled so far.
class DamageMgrNPC : public DamageManagerBase, public MessageSenderWeaponHitNoDamage {
    SEAD_RTTI_OVERRIDE(DamageMgrNPC, DamageManagerBase)
public:
    explicit DamageMgrNPC(ksys::act::Actor* actor);
    ~DamageMgrNPC() override = default;

    s32 getNumCallbacks() override;

private:
    /* 0x80 */ sead::Vector3f mField_80;
};
KSYS_CHECK_SIZE_NX150(DamageMgrNPC, 0x90);

}  // namespace uking::act
