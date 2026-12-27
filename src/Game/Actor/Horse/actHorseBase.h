#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadScopedLock.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/Horse/actHorseReins.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys {
class IMessageBroker;
namespace map {
class Rail;
}  // namespace map
}  // namespace ksys

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Base class of the rideable horse actors.
// TODO: incomplete. Only the members needed so far are declared.
class HorseBase : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(HorseBase, ksys::act::Actor)
public:
    /// Creates the message broker and the other members that are stored at 0xb48.
    void initFieldB48(sead::Heap* heap);

    /// Returns whether the actor referenced by the accessor is a horse.
    static bool isHorse(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the animal type of the horse referenced by the accessor (1 if there is no horse).
    static s32 getRiddenAnimalType(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns this horse's ridden animal type (1 if there is none).
    s32 getRiddenAnimalType();

    /// Returns the amiibo uid hash the horse referenced by the accessor was registered with, or
    /// the empty string if there is none.
    static const sead::SafeString&
    getAmiiboUidHash(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the familiarity of the horse referenced by the accessor.
    static f32 getFamiliarityMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns the nature (temperament) of the horse referenced by the accessor.
    static s32 getNature(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns the collar type of the horse referenced by the accessor.
    static s32 getCollarTypeMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns the mane model name of the horse referenced by the accessor.
    static const sead::SafeString& getManeName(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the horse referenced by the accessor is still creating its equipment.
    static bool isCreatingEquipmentMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Attaches the reins actor that belongs to this horse.
    void attachReinsActor(ksys::act::Actor* actor);
    /// Attaches the saddle actor that belongs to this horse.
    void attachSaddleActor(ksys::act::Actor* actor);

    /// Returns whether the reins actor that belongs to this horse is @a actor. (0x7100e6af2c)
    bool isReinsActor(ksys::act::Actor* actor) const;

    /// Returns the equipment actor if it can be accessed in the current job.
    HorseReins* getManeGrabbedActor();
    HorseReins* getReinsActor();
    HorseReins* getSaddleActor();

    /// Returns the reins actor that belongs to this horse, or nullptr if it does not exist.
    HorseReins* getReinsActorConst() const;
    /// Returns the saddle actor that belongs to this horse, or nullptr if it does not exist.
    HorseReins* getSaddleActorConst() const;

    /// Whether the horse can stop swimming at its current water depth.
    /// The body (0x7100e6bc90) has not been decompiled yet; only its signature is known.
    bool isWaterShallowEnough();

    /// Changes whether the horse may ignore the player while following its leader.
    void setIgnorePlayer(bool ignore);
    bool isIgnoringPlayer() const;

    /// Returns the horse's nature.
    s32 getNature();
    /// Releases the actor with the given id as this horse's eat target.
    void releaseEatTarget(u32 actor_id);

    /// Sets the familiarity of the horse's rideable component.
    void setFamiliarity(f32 familiarity);
    /// Returns the familiarity of the horse's rideable component.
    f32 getFamiliarity();

    /// Returns the horse's mane model name. Locks the equipment section because the mane can be
    /// switched while the horse is running.
    const sead::SafeString& getManeName() const {
        const auto lock = sead::makeScopedLock(mEquipmentCriticalSection);
        return mManeName;
    }

public:
    /// The optional reduced mane and the regular mane are switched by sleeping one of the actors.
    ksys::act::BaseProcLink mReducedManeLink;
    ksys::act::BaseProcLink mManeLink;
    /// Separate from the mane models, this is the part the rider grabs in place of reins.
    ksys::act::BaseProcLink mManeGrabbedLink;
    ksys::act::BaseProcLink mReinsLink;
    ksys::act::BaseProcLink mSaddleLink;
    /// Guards the horse's equipment: the equipment actor links and the mane model name.
    // 0x890
    mutable sead::CriticalSection mEquipmentCriticalSection;
    // 0x8d0: fields that have not been decompiled yet.
    u8 _8d0[0x40];
    /// The horse's mane model name.
    // 0x910
    sead::FixedSafeString<64> mManeName;
    // 0x968: fields that have not been decompiled yet.
    u8 _968[0x1c8];
    // 0xb30: link to the horse that this horse should follow.
    ksys::act::BaseProcLink mLeaderLink;
    // 0xb40: rail the horse walks along, if any.
    ksys::map::Rail* mRail;
    // 0xb48
    ksys::IMessageBroker* mMessageBroker;
    // 0xb50
    u8 _b50[0x20];  // 0xb50
    /// Horse flags. Updated atomically because other threads may also change them.
    /// Known bits: 0 = map icon enabled, 2 = creating equipment, 5 = set by
    /// HorseReinsBindAction when the horse has no reins actor linked, 8 = extra skeletal slot
    /// limit, 9 = extra charge (spur) upgrade unlocked.
    sead::Atomic<u32> mHorseFlags;  // 0xb70
    // 0xb74
    u16 mFlags;
    // 0xb76: fields that have not been decompiled yet.
    u8 _b76[2];
    /// The collar type of the horse.
    // 0xb78
    s32 mCollarType;
    /// The foot/leg type of the horse.
    // 0xb7c
    s32 mFootType;
    // 0xb80: fields that have not been decompiled yet.
    u8 _b80[0x14];
    /// Damage colour of the horse, copied to the equipment actors attached to it.
    // 0xb94
    sead::Color4u8 mDamageColor;
    // 0xb98: fields that have not been decompiled yet.
    u8 _b98[0x68];
    /// The amiibo uid hash used to register the horse, if any.
    // 0xc00
    sead::FixedSafeString<48> mAmiiboUidHash;
    /// Navigation and character controller speed while swimming.
    f32 mSwimSpeed{};
    /// Maximum turn rate in radians per second while swimming.
    f32 mSwimTurnSpeed{};
};

/// Marks the horse's equipment as changed (or not), so that it is re-created from the game data.
void setHorseEquipmentChangedFlag(const ksys::act::ActorLinkConstDataAccess& accessor,
                                  bool changed);
/// Replaces the mane model of the horse referenced by @a accessor with @a name, created on
/// @a heap.
void setHorseMane(const ksys::act::ActorLinkConstDataAccess& accessor, const sead::SafeString& name,
                  sead::Heap* heap);
/// Replaces the reins model of the horse referenced by @a accessor with @a name, created on
/// @a heap.
void setHorseReins(const ksys::act::ActorLinkConstDataAccess& accessor,
                   const sead::SafeString& name, sead::Heap* heap);
/// Replaces the saddle model of the horse referenced by @a accessor with @a name, created on
/// @a heap.
void setHorseSaddle(const ksys::act::ActorLinkConstDataAccess& accessor,
                    const sead::SafeString& name, sead::Heap* heap);

}  // namespace uking::act
