#pragma once

#include <basis/seadTypes.h>
#include <container/seadTList.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class BaseProcLink;

/// A link to one of an actor's "parts" actors, registered under a name.
class ActorPartsEntry : public sead::TListNode<ActorPartsEntry*> {
public:
    /* 0x20 */ BaseProcLink mLink;
    /* 0x30 */ s32 mRefCount;
    /* 0x34 */ u32 mNameHash;
};
KSYS_CHECK_SIZE_NX150(ActorPartsEntry, 0x38);

/// The list of parts actors belonging to an actor, keyed by name.
class ActorParts : public sead::TList<ActorPartsEntry*> {
public:
    explicit ActorParts(Actor* owner) : mOwner(owner) {}

    Actor* getOwner() const { return mOwner; }

private:
    /* 0x18 */ Actor* mOwner;
};
KSYS_CHECK_SIZE_NX150(ActorParts, 0x20);

/// Returns the link to the parts actor registered under `name`, or the dummy link if there is
/// no such parts actor.
BaseProcLink& getActorPartsActor(ActorParts* parts, const sead::SafeString& name);

}  // namespace ksys::act
