#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Event/eventEventPlayer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {
class Event;
}

namespace uking::event {

/// Plays a movie as part of an event.
class EventPlayerMovie : public EventPlayer {
    SEAD_RTTI_OVERRIDE(EventPlayerMovie, EventPlayer)

public:
    EventPlayerMovie(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayerMovie() override;

private:
    u8 _20[0x1c8 - 0x20];
};
KSYS_CHECK_SIZE_NX150(EventPlayerMovie, 0x1c8);

}  // namespace uking::event
