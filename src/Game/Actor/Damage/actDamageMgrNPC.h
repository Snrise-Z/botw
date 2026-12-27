#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/System/actMessageSenderWeaponHitNoDamage.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The damage manager embedded in an NPC. Sensor hits, impacts and wind each have a different
/// source of hit data.
class DamageMgrNPC : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgrNPC, DamageManagerBase)
public:
    explicit DamageMgrNPC(ksys::act::Actor* actor);
    ~DamageMgrNPC() override = default;

    void calcDamage() override;
    s32 getNumCallbacks() override;
    void resetDamage() override;
    bool getPosition(sead::Vector3f* pos) override;
    bool getDamageDir(sead::Vector3f* dir) override;
    bool getHitDirection(sead::Vector3f* dir) override;
    const ksys::phys::MaterialMask* getAttackOtherMaterialMask() override;
    bool getAttackSourceMtx(sead::Matrix34f* mtx) override;
    ksys::act::BaseProcLink* getAttacker() override;
    ksys::act::BaseProcLink* getDamageSourceProcLink() override;
    s32 getAttackDirType(s32* out) override;
    s32 getAttackInfoFlagFC() override;

private:
    enum DamageCause : s32 {
        SensorAttack = 0,
        Impulse = 2,
        Wind = 3,
    };

    void getWindHitDirection(sead::Vector3f* dir) const;

    /* 0x68 */ MessageSenderWeaponHitNoDamage mWeaponHitNoDamage;
    /* 0x80 */ sead::Vector3f mWindHitDirection = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(DamageMgrNPC, 0x90);

}  // namespace uking::act
