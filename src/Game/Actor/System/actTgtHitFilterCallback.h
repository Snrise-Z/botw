#pragma once

#include <math/seadVector.h>

namespace ksys::phys {
class MaterialMask;
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

class AtkSensor;
class TgtSensor;

/// Interface for a callback that can veto a hit on a target sensor.
class TgtHitFilterCallback {
public:
    /// Returns true if the hit should be ignored.
    virtual bool invoke(const sead::Vector3f& position, const sead::Vector3f& direction,
                        const ksys::phys::MaterialMask& material_mask_a,
                        const ksys::phys::MaterialMask& material_mask_b,
                        ksys::phys::RigidBody* body_a, ksys::phys::RigidBody* body_b,
                        AtkSensor* attack_sensor, TgtSensor* target_sensor) = 0;
};

}  // namespace uking::act
