#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// The parameters used to create a NavMeshCharacter.
///
/// The avoidance tuning fields are only consumed by the still undecompiled
/// NavMeshCharacter::init, so their names are provisional.
struct NavMeshCharacterParam {
    NavMeshCharacterParam()
        : position(sead::Vector3f::zero), up(sead::Vector3f::ez), radius(1.0f), height(1.75f),
          avoidance_priority(16), desired_speed(3.0f), max_speed(3.0f),
          max_acceleration(cDefaultLimit), max_deceleration(cDefaultLimit),
          max_angular_velocity(cDefaultLimit), avoidance_radius(1.0f), avoidance_turning_rate(1.0f),
          avoidance_acceleration(100.0f), avoidance_quality(1.0f), avoidance_speed(0.01f),
          avoidance_max_speed(0.0f), type(NavMeshCharacterType::NPC), avoidance_num_obstacles(0),
          avoidance_avoid_others(false), avoidance_enabled(false) {}

    /// Default limit for the movement speeds, effectively unlimited.
    static const f32 cDefaultLimit;

    /// Fills in the tuning parameters that depend on the kind of character.
    void setTypeDefaults(NavMeshCharacterType type);

    sead::Vector3f position;      // 0x00
    sead::Vector3f up;            // 0x0c
    f32 radius;                   // 0x18
    f32 height;                   // 0x1c
    u32 avoidance_priority;       // 0x20
    f32 desired_speed;            // 0x24
    f32 max_speed;                // 0x28
    f32 max_acceleration;         // 0x2c
    f32 max_deceleration;         // 0x30
    f32 max_angular_velocity;     // 0x34
    f32 avoidance_radius;         // 0x38
    f32 avoidance_turning_rate;   // 0x3c
    f32 avoidance_acceleration;   // 0x40
    f32 avoidance_quality;        // 0x44
    f32 avoidance_speed;          // 0x48
    f32 avoidance_max_speed;      // 0x4c
    NavMeshCharacterType type;    // 0x50
    s32 avoidance_num_obstacles;  // 0x54
    bool avoidance_avoid_others;  // 0x58
    bool avoidance_enabled;       // 0x59
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacterParam, 0x5c);

}  // namespace ksys::phys
