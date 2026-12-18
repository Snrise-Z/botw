#include "Game/Actor/actBeamActorLink.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

namespace uking {

bool acquireOrCreateBeamActorLink(BeamActorLink**& out, sead::Heap* heap, BeamActorLink** link) {
    out = nullptr;

    if (!link)
        return false;

    BeamActorLink* beam_link = *link;
    if (beam_link) {
        if (!sead::IsDerivedFrom<BeamActorLink>(beam_link))
            return false;
        ++beam_link->mRefCount;
    } else {
        beam_link = new (heap) BeamActorLink;
        if (!beam_link)
            return false;
        beam_link->mRefCount = 1;
        *link = beam_link;
    }

    out = link;
    return true;
}

}  // namespace uking
