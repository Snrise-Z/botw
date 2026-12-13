#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

class hkaiWorld;

namespace ksys::phys {

class HavokAI;

SEAD_ENUM(NavMeshCharacterType, Player, Horse, Enemy, Guardian, NPC, NPCGoron, NPCSwimmer,
          NPCGerudoPassable, Fish, Animal, SmallAnimal, DomesticAnimal, PoorSwimmer, GoodSwimmer,
          IceSwimmer, FireEnemy, WolfLink, GiantEnemy, GiantSwimmer, TallEnemy, Lynel)

bool navMeshCharacterTypeFromText(NavMeshCharacterType& value, const sead::SafeString& text);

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
          _4c(0.0f), type(NavMeshCharacterType::NPC), avoidance_num_obstacles(0),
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
    f32 _4c;                      // 0x4c
    NavMeshCharacterType type;    // 0x50
    s32 avoidance_num_obstacles;  // 0x54
    bool avoidance_avoid_others;  // 0x58
    bool avoidance_enabled;       // 0x59
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacterParam, 0x5c);

/// Partial definition. Only the members used by decompiled code so far are modelled; the class
/// itself and its remaining fields are still undecompiled.
class NavMeshCharacter {
public:
    // The second parameter's type is inferred; the (still undecompiled) constructor ignores it.
    NavMeshCharacter(const sead::SafeString& name, hkaiWorld* world);
    void init(const NavMeshCharacterParam& param, sead::Heap* heap, HavokAI* havokAI);

    sead::Vector3f& getPosition() { return mPosition; }

    /// Returns the character's state while holding the lock.
    /// The meaning of the state values has not been decompiled yet.
    u8 getState() const {
        mCS.lock();
        const u8 state = mState;
        mCS.unlock();
        return state;
    }

    /// The low 16 bits hold the id of the nav mesh data queried for the current ground.
    u32 getNavMeshInfo() const { return mNavMeshInfo; }

    f32 getSearchRadius() const { return mSearchRadius; }
    f32 getSearchRadiusScale() const { return mSearchRadiusScale; }

private:
    // TODO: name the remaining fields once NavMeshCharacter is decompiled.
    u8 _0[0x1e0];                       // 0x0
    mutable sead::CriticalSection mCS;  // 0x1e0
    u8 _220[0x28];                      // 0x220
    sead::Vector3f mPosition;           // 0x248
    u8 _254[0x40];                      // 0x254
    u8 mState;                          // 0x294
    u8 _295[0xf];                       // 0x295
    volatile u32 mNavMeshInfo;          // 0x2a4
    f32 mSearchRadius;                  // 0x2a8
    f32 mSearchRadiusScale;             // 0x2ac
    u8 _2b0[0x38];                      // 0x2b0
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacter, 0x2e8);

}  // namespace ksys::phys
