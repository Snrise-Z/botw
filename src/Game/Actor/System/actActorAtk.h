#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "Game/Actor/System/actTgtSensor.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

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

/// A single entry of the 16-entry hit history: the attack sensor that produced the hit, the ID of
/// the actor it belongs to and a timer that counts the entry back down.
struct HitHistory16Entry {
    /* 0x00 */ ksys::act::PhysicsUserTag* mSensor = nullptr;
    /* 0x08 */ u32 mActorId = 0;
    /* 0x0c */ f32 mTimer = 0;
};
KSYS_CHECK_SIZE_NX150(HitHistory16Entry, 0x10);

/// Hit history used by ActorAtk. The entries are owned by the surrounding attack hit list.
struct HitHistory16 {
    /* 0x00 */ u32 mLastActorId = 0xffffffff;
    /* 0x04 */ u32 _4 = 0;
    /* 0x08 */ HitHistory16Entry* mEntries = nullptr;
    /* 0x10 */ u32 mCapacity = 0;
    /* 0x14 */ u32 mHead = 0;
    /* 0x18 */ u32 mCount = 0;
    /* 0x1c */ u32 _1c = 0;
};
KSYS_CHECK_SIZE_NX150(HitHistory16, 0x20);

/// The attack component of an actor. It owns the attack sensor, the target sensor, the attack
/// information that was collected by them and the hit history.
class ActorAtk {
    SEAD_RTTI_BASE(ActorAtk)

public:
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
    /* 0x48 */ void* mSensorAttackInfoArray = nullptr;
    /* 0x50 */ sead::Buffer<ksys::phys::ContactPointInfo*> mTgtContactInfos;
    /* 0x60 */ sead::Buffer<ksys::phys::CollisionInfo*> mTgtCollisionInfos;
    /* 0x70 */ TgtSensor* mTgtSensor = nullptr;
    /* 0x78 */ u8 mField78 = 0;
};
KSYS_CHECK_SIZE_NX150(ActorAtk, 0x80);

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
