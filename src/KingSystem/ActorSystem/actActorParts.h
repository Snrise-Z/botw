#pragma once

#include <basis/seadTypes.h>
#include <container/seadTList.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {

/// A link to one of an actor's "parts" actors, registered under a name.
class ActorPartsEntry : public sead::TListNode<ActorPartsEntry*> {
public:
    /* 0x20 */ BaseProcLink mLink;
    /* 0x30 */ s32 mRefCount;
    /* 0x34 */ u32 mNameHash;
};
KSYS_CHECK_SIZE_NX150(ActorPartsEntry, 0x38);

/// The list of parts actors belonging to an actor, keyed by name.
class ActorParts : public sead::TList<ActorPartsEntry*> {};
KSYS_CHECK_SIZE_NX150(ActorParts, 0x18);

/// Returns the link to the parts actor registered under `name`, or the dummy link if there is
/// no such parts actor.
BaseProcLink& getActorPartsActor(ActorParts* parts, const sead::SafeString& name);

/// Registers `name` in the parts actor list and increases its reference count,
/// creating the entry if it does not exist yet.
/// @return whether the entry could be created.
/// The body (0x7100d3ced8) has not been decompiled yet; only its signature is known.
bool addActorPartsActorRef(ActorParts* parts, const sead::SafeString& name, sead::Heap* heap);

/// Decreases the reference count of the parts actor registered under `name` and removes the entry
/// once the count reaches zero.
/// @return whether an entry with that name was found.
/// The body (0x7100d3cfec) has not been decompiled yet; only its signature is known.
bool removeActorPartsActorRef(ActorParts* parts, const sead::SafeString& name);

/// Clears the link to the parts actor registered under `name`.
/// @return whether an entry with that name was found.
/// The body (0x7100d3d2b4) has not been decompiled yet; only its signature is known.
bool resetActorPartsActor(ActorParts* parts, const sead::SafeString& name);

/// Registers `proc` as the parts actor for `name`.
/// @return whether the link was updated.
/// The body (0x7100d3d108) has not been decompiled yet; only its signature is known.
bool setActorPartsActor(ActorParts* parts, const sead::SafeString& name, BaseProc* proc);

/// Stores `link` in the parts actor entry registered under `name`, unless the entry already
/// refers to a different live parts actor.
/// @return whether the entry's link was updated.
/// The body (0x7100d3d1e0) has not been decompiled yet; only its signature is known.
bool setActorPartsActorLink(ActorParts* parts, const sead::SafeString& name,
                            const BaseProcLink& link);

}  // namespace ksys::act
