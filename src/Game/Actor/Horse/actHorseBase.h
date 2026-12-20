#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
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

    /// Returns the reins actor that belongs to this horse, or nullptr if it does not exist.
    HorseReins* getReinsActorConst() const;
    /// Returns the saddle actor that belongs to this horse, or nullptr if it does not exist.
    HorseReins* getSaddleActorConst() const;

    /// Returns the horse's nature.
    s32 getNature();
    /// Releases the actor with the given id as this horse's eat target.
    void releaseEatTarget(u32 actor_id);

public:
    // 0x840: fields that have not been decompiled yet.
    u8 _840[0x30];
    /// Link to the reins actor that belongs to this horse.
    // 0x870
    ksys::act::BaseProcLink mReinsLink;
    // 0x880: fields that have not been decompiled yet.
    u8 _880[0x2b0];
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
    u8 _b76[0x1e];
    /// Damage colour of the horse, copied to the equipment actors attached to it.
    // 0xb94
    sead::Color4u8 mDamageColor;
};

}  // namespace uking::act
