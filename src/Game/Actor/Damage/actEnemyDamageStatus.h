#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/System/actMessageReceiverDamageField.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Damage status for enemies that have status damage parameters: unlike CommonDamageStatus it
/// also handles elemental damage from the chemical statuses.
class EnemyDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(EnemyDamageStatus, DamageStatus)
public:
    explicit EnemyDamageStatus(ksys::act::Actor* owner) : mOwner(owner) { mReceiver.mValue = 2; }

private:
    /* 0x08 */ u16 mFlags{};
    /* 0x0a */ u8 mField_0a{};
    /* 0x10 */ ksys::act::Actor* mOwner;
    /* 0x18 */ s32 mField_18 = -1;
    /* 0x1c */ u32 mField_1c[2]{};
    /* 0x24 */ u32 mField_24[2]{};
    /* 0x30 */ MessageReceiverDamageField mReceiver;
    /* 0x68 */ u8 mField_68{};
};
KSYS_CHECK_SIZE_NX150(EnemyDamageStatus, 0x70);

}  // namespace uking::act
