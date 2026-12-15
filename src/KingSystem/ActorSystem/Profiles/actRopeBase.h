#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {

class RopeBase : public Actor {
    SEAD_RTTI_OVERRIDE(RopeBase, Actor)

public:
    explicit RopeBase(const CreateArg& arg);
    ~RopeBase() override;

    void enableContactLayer(phys::ContactLayer layer);

    void actorHpStuff() override;

    virtual void m148() {}
    virtual void m149() {}
    virtual void m150();

    /// Returns whether the rope has been cut.
    bool isCut() const { return mIsCut; }
    /// Returns the rope's state; set to 3 once the rope has been cut off.
    s32 getState() const { return mState; }
    /// Returns whether a part of the rope has burned away.
    bool isBurntOut() const { return mIsBurntOut; }

    // The bodies below have not been decompiled yet; only their signatures are known.
    void sub_7100ECD77C(phys::RigidBody* body, s32 index, const sead::Vector3f& a,
                        const sead::Vector3f& b);
    void sub_7100ECDC38(Actor* actor, phys::RigidBody* body, bool flag, const sead::Vector3f& a,
                        const sead::Vector3f& b);
    void sub_7100ECDE98();
    void sub_7100ECE140();
    void sub_7100ECE1AC(f32 value);
    void sub_7100ECE228(const sead::Vector3f& value);
    void sub_7100ECE29C(f32 value);
    void sub_7100ECE318(f32 value);
    void sub_7100ECE394(f32 value);
    f32 sub_7100ECE76C() const;
    void sub_7100ECEA68(Actor* actor, bool flag);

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
