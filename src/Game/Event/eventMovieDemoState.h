#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Event/evtMovieDemoStateBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::event {

/// Tracks the state of the demo movie that is playing for an event.
class MovieDemoState : public ksys::evt::MovieDemoStateBase {
public:
    MovieDemoState();

private:
    u8 _8[8];     // 0x08
    u16 _10 = 0;  // 0x10
    u8 _12 = 0;   // 0x12
};
KSYS_CHECK_SIZE_NX150(MovieDemoState, 0x18);

}  // namespace uking::event
