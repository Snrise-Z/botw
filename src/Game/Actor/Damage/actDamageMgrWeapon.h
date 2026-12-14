#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::act {

/// The damage manager used by weapon actors (swords, shields, bows, ...).
///
/// Only the members needed by the derived damage managers are modelled so far.
class DamageMgrWeapon : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgrWeapon, DamageManagerBase)
public:
    explicit DamageMgrWeapon(ksys::act::Actor* actor);

    bool canTakeDamage() override;

    virtual void setLifeDamage(f32 damage);
    virtual s32 getLifeDamage();
    virtual void m52();
    virtual bool m53();
};
KSYS_CHECK_SIZE_NX150(DamageMgrWeapon, 0x68);

}  // namespace uking::act
