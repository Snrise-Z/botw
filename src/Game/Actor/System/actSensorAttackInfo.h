#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/System/actHitInfoBaseMaybe.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

class AtkSensor;

/// Records the result of an attack sensor hitting something. The attacking sensor's parameters
/// are copied into this object and used by the damage manager.
class SensorAttackInfo : public HitInfoBaseMaybe {
public:
    SensorAttackInfo();
    ~SensorAttackInfo();

    bool hasAttackType(u32 type) const;
    bool hasAttackAttr(u32 attr) const;

    /// Fills in the information from a contact between an attacker's attack sensor
    /// (`attacker_sensor`/`attacker_body`) and another body (`target_sensor`/`target_body`).
    void initFromHit(const sead::Vector3f& hit_position, const sead::Vector3f& direction,
                     const ksys::phys::MaterialMask& attacker_material_mask,
                     const ksys::phys::MaterialMask& target_material_mask,
                     ksys::phys::RigidBody* attacker_body, ksys::phys::RigidBody* target_body,
                     AtkSensor* attacker_sensor, AtkSensor* target_sensor);

    /* 0x50 */ u32 mAttackType = 0;
    /* 0x54 */ u32 mAttackAttr = 0;
    /* 0x58 */ sead::Matrix34f mMtx;
    /* 0x88 */ sead::Vector3f mLinearVelocity{0, 0, 0};
    /* 0x94 */ sead::Vector3f mDir{0, 0, 1};
    /* 0xa0 */ sead::Vector3f mAttackVelocity{0, 0, 0};
    /* 0xac */ u32 mImpact = 0;
    /* 0xb0 */ u32 mDamage = 0;
    /* 0xb4 */ u32 mShieldBreakPower = 0;
    /* 0xb8 */ u32 mFieldB8 = 1;
    /* 0xbc */ u32 mDirType = 0xffffffff;
    /* 0xc0 */ ksys::phys::RigidBody* mTargetBody = nullptr;
    /* 0xc8 */ ksys::phys::RigidBody* mAttackerBody = nullptr;
    /* 0xd0 */ ksys::phys::ContactLayer mContactLayer = ksys::phys::ContactLayer::SensorNoHit;
    /* 0xd8 */ ksys::act::BaseProcLink mAttackerLink;
    /* 0xe8 */ ksys::act::BaseProcLink mDamageSourceLink;
    /* 0xf8 */ s32 mElementIndex = -1;
    /* 0xfc */ u8 mFlags = 0;
};
KSYS_CHECK_SIZE_NX150(SensorAttackInfo, 0x100);

/// Computes the spin direction of the hit and writes it to the attack info.
/// (defined in another translation unit)
void calcAttackHitSpinDir(SensorAttackInfo* info, ksys::phys::RigidBody* body);

/// Returns whether @a actor has any sensor attack information recorded.
bool hasSensorAttackInfo(ksys::act::Actor* actor);

/// Returns whether any of @a actor's recorded sensor attack information has a specific attack
/// type. The body (0x71007a274c) has not been decompiled yet; only its signature is known.
bool hasSensorAttackOfType(ksys::act::Actor* actor);

/// Applies the impulse recorded in @a info to @a actor.
/// The body (0x7100733e24) has not been decompiled yet; only its signature is known.
void applyAttackImpulse(ksys::act::Actor* actor, const sead::Vector3f& impulse,
                        SensorAttackInfo* info, SensorAttackInfo* source_info);

/// Returns the number of sensor attack information entries recorded for @a actor.
s32 getNumSensorAttackInfo(ksys::act::Actor* actor);

/// Returns @a actor's sensor attack info for the given @a index, or null if unavailable.
SensorAttackInfo* getSensorAttackInfo(ksys::act::Actor* actor, s32 index);

/// Returns the sensor attack info that dealt the most recent hit to @a actor, or null if there
/// is none.
SensorAttackInfo* getCurrentDamageAttackInfo(ksys::act::Actor* actor);

}  // namespace uking::act
