#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "Game/Actor/System/actHitHistory16.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/System/actTgtSensor.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

/// The sensor attack information that was collected by the target sensor. The entries are owned
/// by the target sensor; ActorAtk only reads the number of collected infos.
struct SensorAttackInfoList {
    /* 0x000 */ SensorAttackInfo mAttackInfos[8];
    /* 0x800 */ s16 mNumSensorAttackInfos;
    /* 0x802 */ bool mHasSensorAttackHit;
    /* 0x804 */ u32 _804;
    /// Hit history and its entries; not read by ActorAtk itself yet.
    /* 0x808 */ u8 _808[0x8e0 - 0x808];
};
KSYS_CHECK_SIZE_NX150(SensorAttackInfoList, 0x8e0);

/// The attack component of an actor. It owns the attack sensor, the target sensor, the attack
/// information that was collected by them and the hit history.
class ActorAtk {
    SEAD_RTTI_BASE(ActorAtk)

public:
    explicit ActorAtk(ksys::act::Actor* actor);

    /// Initialises the attack component.
    /// The body (0x710079d7b0) has not been decompiled yet; only its signature is known.
    bool init(sead::Heap* heap);
    /// Destroys the attack component's sensor data.
    void free();

    /// Returns the number of attack infos that were collected by the attack sensors.
    s32 getNumAttackInfo() const;
    /// Returns the number of sensor attack infos that were collected by the target sensor.
    s32 getNumSensorAttackInfo() const;
    /// Returns the attack info at @a index, or a dummy info if there is none.
    AttackInfo* getAttackInfo(s32 index) const;
    /// Returns the sensor attack info at @a index, or a dummy info if there is none.
    SensorAttackInfo* getSensorAttackInfo(s32 index) const;
    /// Returns whether any attack info was collected by the attack sensors.
    bool hasAttackInfo() const;
    /// Returns whether any sensor attack info was collected by the target sensor.
    bool hasSensorAttackInfo() const;
    /// Resets the collected hits and sensor attack infos.
    bool reset();
    /// Resets the collected hits and sensor attack infos; unlike reset(), it returns nothing.
    void resetImpl();

    /// Copies the attack infos collected by @a other into this component.
    void copyAttackInfosFrom(ActorAtk* other);

    /// Records the hits collected by the attack sensors and the sensor contact hits.
    class AttackHitListMaybe {
    public:
        ~AttackHitListMaybe();

        void reset();

        /// Adds the hits found in the given contact point infos to the list.
        void addAttackInfo(const sead::Buffer<ksys::phys::ContactPointInfo*>& contact_infos,
                           ksys::act::Actor* actor);

        /// Records the sensor contact hits found in the given collision infos.
        void
        collectSensorContactHits(const sead::Buffer<ksys::phys::CollisionInfo*>& collision_infos,
                                 ksys::act::Actor* actor);

        void assign(const AttackHitListMaybe& other);

        AttackInfo& attackInfoAt(s32 index) {
            if (u32(index) < 8)
                return mAttackInfos[index];
            return mAttackInfos[0];
        }
        const AttackInfo& attackInfoAt(s32 index) const {
            if (u32(index) < 8)
                return mAttackInfos[index];
            return mAttackInfos[0];
        }

        /* 0x000 */ AttackInfo mAttackInfos[8];
        /* 0x3c0 */ s16 mNumAttackInfos{};
        /* 0x3c2 */ bool mHasSensorContactHit{};
        /* 0x3c4 */ u32 _3c4{};
        /* 0x3c8 */ HitHistory16 mHitHistory16;
        /* 0x3e8 */ HitHistory16Entry mHitHistory16Entries[8];
    };
    KSYS_CHECK_SIZE_NX150(AttackHitListMaybe, 0x468);

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /// Vtable of a second, not yet identified base subobject.
    /* 0x10 */ u8 _10[8]{};
    /* 0x18 */ AttackHitListMaybe* mAttackHitList = nullptr;
    /* 0x20 */ sead::Buffer<ksys::phys::ContactPointInfo*> mAttackContactInfos;
    /* 0x30 */ sead::Buffer<ksys::phys::CollisionInfo*> mAttackCollisionInfos;
    /* 0x40 */ AtkSensor* mAtkSensor = nullptr;
    /// Sensor attack info array. Managed by destroySensorAttackInfoArray/clearSensorAttackInfos.
    /* 0x48 */ SensorAttackInfoList* mSensorAttackInfoArray = nullptr;
    /* 0x50 */ sead::Buffer<ksys::phys::ContactPointInfo*> mTgtContactInfos;
    /* 0x60 */ sead::Buffer<ksys::phys::CollisionInfo*> mTgtCollisionInfos;
    /* 0x70 */ TgtSensor* mTgtSensor = nullptr;
    /* 0x78 */ u8 mField78 = 0;
};
KSYS_CHECK_SIZE_NX150(ActorAtk, 0x80);

/// Destroys the sensor attack info array's entries and releases its resources.
void destroySensorAttackInfoArray(SensorAttackInfoList* infos);

/// Resets every sensor attack info collected by the target sensor.
void clearSensorAttackInfos(SensorAttackInfoList* infos);

/// Returns whether @a actor has any recorded attack information.
bool hasAttackInfo(ksys::act::Actor* actor);

/// Returns @a actor's recorded attack information for @a index, or null if there is none.
AttackInfo* getAttackInfo(ksys::act::Actor* actor, s32 index);

/// Returns whether `bit` is set in the accessed actor's damage manager flags.
bool checkActorDamageMgrFlagBit(const ksys::act::ActorLinkConstDataAccess& accessor, u32 bit);

/// Returns whether the target has no damage reaction for the given attack.
bool hasNoDamageReactionForAttack(const ksys::act::ActorLinkConstDataAccess& accessor,
                                  u32 attack_type, u32 attack_attr);

/// Returns whether the attack is blocked by terrain between the two bodies.
bool isAttackBlockedByObstacle(ksys::phys::RigidBody* body_a, ksys::phys::RigidBody* body_b,
                               AtkSensor* attack_sensor, ksys::act::PhysicsUserTag* target_sensor,
                               const u32* attack_type);

/// Refreshes the timer of the hit history entry matching `sensor`.
bool refreshHitHistory16Entry(HitHistory16* history, ksys::act::PhysicsUserTag* sensor,
                              u32 actorId);

/// Adds a hit history entry for `sensor`.
void addHitHistory16Entry(HitHistory16* history, ksys::act::PhysicsUserTag* sensor, u32 actorId);

/// Updates the timers of all hit history entries and removes the expired ones.
void updateHitHistory16Timers(HitHistory16* history);

}  // namespace uking::act

namespace ksys::act::acc {

/// Returns the state of the accessed actor's ActorFlag2 bit 6.
bool isActorFlag2Bit6Set(const ActorLinkConstDataAccess& accessor);

}  // namespace ksys::act::acc
