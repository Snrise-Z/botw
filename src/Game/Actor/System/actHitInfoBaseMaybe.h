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
                          ksys::act::PhysicsUserTag* target_sensor, AtkSensor* attacker_sensor);

    HitInfoBaseMaybe& operator=(HitInfoBaseMaybe& other);

    /* 0x00 */ sead::Vector3f mPosition{0, 0, 0};
    /* 0x0c */ sead::Vector3f mNormal{0, 0, 1};
    /// Guard related flags set by initHitWithGuard.
    /// Bit 0: the hit was guarded. Bit 1: the hit was parried (guard just).
    /// Bit 3: the hit was reflected by a beam.
    /* 0x18 */ u32 mFlags = 0;
    // 0x1c is padding required to align the material masks.
    /* 0x20 */ ksys::phys::MaterialMask mAttackerMaterialMask;
    /* 0x38 */ ksys::phys::MaterialMask mTargetMaterialMask;
};
KSYS_CHECK_SIZE_NX150(HitInfoBaseMaybe, 0x50);

}  // namespace uking::act
