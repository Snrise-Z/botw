#pragma once

#include "KingSystem/Event/evtEvent.h"

namespace ksys::evt {

/// Event that plays back a movie.
class EventMovie : public Event {
public:
    EventMovie(const InitArg& arg);
    virtual ~EventMovie();

private:
    u8 _620[0x730 - 0x620];  // 0x620
};
KSYS_CHECK_SIZE_NX150(EventMovie, 0x730);

}  // namespace ksys::evt
