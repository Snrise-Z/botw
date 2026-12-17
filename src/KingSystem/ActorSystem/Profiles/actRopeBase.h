#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class RopeBase : public Actor {
    SEAD_RTTI_OVERRIDE(RopeBase, Actor)

public:
    explicit RopeBase(const CreateArg& arg);
    ~RopeBase() override;

    void enableContactLayer(phys::ContactLayer layer);

    void actorHpStuff() override;

    void preDelete2_(const BaseProc::PreDeleteArg& arg) override;

    /// Notifies the rope's end actors that the rope has ended.
    virtual void notifyEndActorsMaybe() {}
    /// Cancels a Magnesis grab on the rope.
    virtual void cancelMagneGrab() {}
    /// Writes the actor and the position and velocity of the rope's first contact point into
    /// @a out_actor, @a out_pos and @a out_vel.
    /// @return whether a contact point was found.
    virtual bool getImpactInfo(Actor** out_actor, sead::Vector3f* out_pos, sead::Vector3f* out_vel);

    /// Returns whether the rope has been cut.
    bool isCut() const { return mIsCut; }
    /// Returns the rope's state; set to 3 once the rope has been cut off.
    s32 getState() const { return mState; }
    /// Returns whether a part of the rope has burned away.
    bool isBurntOut() const { return mIsBurntOut; }

    /// Removes the rope's rigid bodies from the world.
    /// The body (0x7100ecde98) has not been decompiled yet; only its signature is known.
    void removeRigidBodiesFromWorld();

    /// Tears down the rope's physics constraints. The body (0x7100eced04) has not been
    /// decompiled yet; only its signature is known.
    void destroyPhysicsConstraints(bool do_not_destruct_immediately);

private:
    // 0x840
    u8 _840[0x80];
    // 0x8c0
    BaseProcLink mRopeActorLinks[2];
    // 0x8e0
    u8 _8e0[0x74];
    // 0x954
    u8 _954;
    /// Set while the rope has been cut.
    // 0x955
    bool mIsCut;
    // 0x956
    u8 _956[0x16];
    /// Rope state; set to 3 once the rope has been cut off.
    // 0x96c
    s32 mState;
    /// Set while a part of the rope has burned away.
    // 0x970
    bool mIsBurntOut;
    // 0x971
    u8 _971[0x5f];
    // 0x9d0
    BaseProcHandle mHandle;
    // 0x9e0
    u8 _9e0[0x20];
};
KSYS_CHECK_SIZE_NX150(RopeBase, 0xa00);

}  // namespace ksys::act
