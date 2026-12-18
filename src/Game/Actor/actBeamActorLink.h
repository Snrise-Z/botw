#pragma once

#include "Game/Actor/actActorLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking {

/// Reference to the beam actor spawned by a beam action. Unlike ActorLink, it is reference
/// counted, because the AI tree variable and the actor sharing it both keep a reference.
class BeamActorLink : public ActorLink {
    SEAD_RTTI_OVERRIDE(BeamActorLink, ActorLink)
public:
    BeamActorLink() = default;

    /// Number of owners that reference this link.
    u32 mRefCount = 0;  // 0x18
};
KSYS_CHECK_SIZE_NX150(BeamActorLink, 0x20);

/// Acquires a reference to the beam actor link stored in @a link, creating a new link on
/// @a heap if the slot is still empty. @a out receives the address of the slot that holds the
/// link so that the owner can release its reference later.
bool acquireOrCreateBeamActorLink(BeamActorLink**& out, sead::Heap* heap, BeamActorLink** link);

}  // namespace uking
