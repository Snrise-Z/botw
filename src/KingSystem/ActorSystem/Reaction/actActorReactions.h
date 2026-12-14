#pragma once

#include <container/seadBuffer.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::reaction {

class ContactReactionUnit;

/// Holds the contact reaction units of an actor.
class ActorReactions {
public:
    ActorReactions();

    void calc();

    bool init(act::Actor* actor, sead::Heap* heap);

private:
    sead::Buffer<ContactReactionUnit*> mUnits;
    /// Set once the units have received their one-time pre-delete callback.
    bool mPreDeleteDone = false;
};
KSYS_CHECK_SIZE_NX150(ActorReactions, 0x18);

}  // namespace ksys::reaction
