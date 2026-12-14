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

/// Ensures that there is an entry for `name` in @a parts, allocating one on @a heap if needed.
/// The body (0x7100d3ced8) has not been decompiled yet; only its signature is known.
bool addActorPartsActor(ActorParts* parts, const sead::SafeString& name, sead::Heap* heap);

/// Clears the link to the parts actor registered under `name`.
/// @return whether an entry with that name was found.
/// The body (0x7100d3d2b4) has not been decompiled yet; only its signature is known.
bool resetActorPartsActor(ActorParts* parts, const sead::SafeString& name);

/// Registers `proc` as the parts actor for `name`.
/// @return whether the link was updated.
/// The body (0x7100d3d108) has not been decompiled yet; only its signature is known.
bool setActorPartsActor(ActorParts* parts, const sead::SafeString& name, BaseProc* proc);

}  // namespace ksys::act
