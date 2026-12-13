#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::act {

/// The concrete damage manager that actors use.
///
/// Only the RTTI is modelled so far: user code casts the damage manager returned by
/// ksys::act::Actor::getDamageMgr() to this type before adding damage callbacks.
class DamageManager : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageManager, DamageManagerBase)
public:
    explicit DamageManager(ksys::act::Actor* actor) : DamageManagerBase(actor) {}
};

}  // namespace uking::act
