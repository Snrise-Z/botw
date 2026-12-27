#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class BoneControl;
}

namespace ksys::act {

class Actor;
class BoneControl;

/// Owns the optional spine and eye controller of an actor.
class ActorBoneControl {
public:
    ActorBoneControl();
    bool init(Actor* actor, const res::BoneControl* resource, sead::Heap* heap);

    BoneControl* getBoneControl() const { return mBoneControl; }

    /// Stops the bone control from rotating the actor's bones.
    /// The body (0x7100d82fb4) has not been decompiled yet; only its signature is known.
    void stop();
    /// Lets the bone control rotate the actor's bones again.
    /// The body (0x7100d82fc4) has not been decompiled yet; only its signature is known.
    void resume();

    void setRateScale(f32 rate);

private:
    /* 0x00 */ BoneControl* mBoneControl = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorBoneControl, 0x8);

}  // namespace ksys::act
