#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Only the parts of Bullet that are needed so far are modelled here.
class Bullet : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Bullet, ksys::act::Actor)
public:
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
};

}  // namespace uking::act
