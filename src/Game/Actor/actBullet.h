#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// Only the parts of Bullet that are needed so far are modelled here.
class Bullet : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Bullet, ksys::act::Actor)
public:
    /// Returns whether the accessed actor is a bullet that is being held.
    static bool isHold(const ksys::act::ActorLinkConstDataAccess& accessor);
    /// Returns whether the accessed actor is an arrow that is fitted or being shot.
    static bool isFittingOrShootingArrow(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Sets the actor that fired this bullet.
    void setAttackerMaybe(ksys::act::Actor* actor);
    /// Sets the actor that owns this bullet.
    void setOwner(ksys::act::Actor* actor);

    /* 0x840 */ u8 _840[0x350];
    /* 0xb90 */ ksys::act::BaseProcLink mAttackerLink;
    /* 0xba0 */ ksys::act::BaseProcLink mOwnerLink;
    /* 0xbb0 */ u8 _bb0[0x20];
    /// Link to the actor this bullet is associated with; used by
    /// uking::act::getBulletLinkedToActor.
    /* 0xbd0 */ ksys::act::BaseProcLink mLinkedActorLink;
    /* 0xbe0 */ u8 _be0[0x114];
    /// Bit 0x20 is set while the player hit by this bullet is in a damage or death action.
    /* 0xcf4 */ u16 mFlags = 0;
};

}  // namespace uking::act
