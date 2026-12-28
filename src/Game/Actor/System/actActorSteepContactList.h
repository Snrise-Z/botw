#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/actOnGroundContact.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {

class ActorSteepContactList {
public:
    virtual ~ActorSteepContactList();
    virtual void collect(ksys::act::Actor* actor) = 0;

    /// Starts a new collection pass without releasing the previous records' links.
    void clear();

protected:
    sead::SafeArray<OnGroundContact, 8> mContacts;
    s32 mNumContacts = 0;
};
KSYS_CHECK_SIZE_NX150(ActorSteepContactList, 0x2d0);

}  // namespace uking::act
