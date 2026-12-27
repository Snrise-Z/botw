#pragma once

#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// Returns the owner link of the bullet accessed by @a accessor, or the dummy link if the accessed
/// actor is not a bullet.
/// The body (0x71000056e4) has not been decompiled yet; only its signature is known.
ksys::act::BaseProcLink* getBulletOwnerLink(ksys::act::ActorLinkConstDataAccess* accessor);

/// Only the parts of Bullet that are needed so far are modelled here.
class Bullet : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Bullet, DynamicActor)
public:
    /// Returns whether the bullet is being held by the specified owner.
    static bool isHoldByOwner(const ksys::act::ActorLinkConstDataAccess& accessor,
                              const ksys::act::ActorLinkConstDataAccess& owner);
    /// Returns whether the accessed actor is a bullet that is being held.
    static bool isHold(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the accessed actor is an arrow that is fitted or being shot.
    static bool isFittingOrShootingArrow(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Sets the actor that fired this bullet.
    void setAttackerMaybe(ksys::act::Actor* actor);
    /// Copies @a link into the bullet's attacker link.
    void setAttackerMaybe(const ksys::act::BaseProcLink& link);
    /// Sets the actor that owns this bullet.
    void setOwner(ksys::act::Actor* actor);
    /// Copies @a link into the bullet's owner link.
    void setOwner(const ksys::act::BaseProcLink& link);

    /* 0xb90 */ ksys::act::BaseProcLink mAttackerLink;
    /* 0xba0 */ ksys::act::BaseProcLink mOwnerLink;
    /* 0xbb0 */ u8 _bb0[0x20];
    /// Link to the actor this bullet is associated with; used by
    /// uking::act::getBulletLinkedToActor.
    /* 0xbd0 */ ksys::act::BaseProcLink mLinkedActorLink;
    /* 0xbe0 */ u8 _be0[0x114];
    /// Bit 0x20 is set while the player hit by this bullet is in a damage or death action.
    /* 0xcf4 */ u16 mFlags = 0;
    /* 0xcf6 */ u8 _cf6[0x6];
    /// The "BaseAttackPowerRatio" of the bow that shot this bullet (see
    /// Weapon::getBowBaseAttackPowerRatio); Explode scales the explosion power by it.
    /* 0xcfc */ f32 mBowBaseAttackPowerRatio{};
};

}  // namespace uking::act
