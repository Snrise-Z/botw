#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class PhysicsUserTag;
}

namespace uking::act {

class AtkSensor;

/// Base class for information about a hit that has been recorded by an attack sensor.
///
/// The meaning of the fields is not fully known yet.
class HitInfoBaseMaybe {
public:
    HitInfoBaseMaybe();

    /// Clears the guard/flags field.
    void resetFlags();

    /// Initialises the hit position, normal, material masks, guard flags and the attack
    /// parameters from the two attack sensors.
    void initHitWithGuard(const sead::Vector3f& position, const sead::Vector3f& normal,
                          const ksys::phys::MaterialMask& attacker_material_mask,
                          const ksys::phys::MaterialMask& target_material_mask,
                          ksys::act::PhysicsUserTag* target_sensor,
                          ksys::act::PhysicsUserTag* attacker_sensor);

    HitInfoBaseMaybe& operator=(const HitInfoBaseMaybe& other);

    /* 0x00 */ sead::Vector3f mPosition;
    /* 0x0c */ sead::Vector3f mNormal{0, 0, 1};
    /// Guard related flags (set by initHitWithGuard).
    /* 0x18 */ u32 mFlags = 0;
    /* 0x1c */ u32 _1c;
    /* 0x20 */ ksys::phys::MaterialMask mMaterialMask1;
    /* 0x38 */ ksys::phys::MaterialMask mMaterialMask2;
};
KSYS_CHECK_SIZE_NX150(HitInfoBaseMaybe, 0x50);

}  // namespace uking::act
