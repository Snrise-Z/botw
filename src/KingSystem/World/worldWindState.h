#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::world {

/// The state of the automatic wind. It picks a wind direction and speed over time.
class WindState {
public:
    virtual ~WindState() = default;

    /// Set once the current wind has been held long enough and a reroll should be started.
    bool mShouldReroll;  // 0x08
    /// State of the reroll state machine.
    s32 mState;  // 0x0c
    /// Progress of the reroll transition, from 1 (old wind) down to 0 and back up to 1.
    f32 mTransition;  // 0x10
    f32 _14;          // 0x14
    f32 _18;          // 0x18
    f32 _1c;          // 0x1c
    f32 _20;          // 0x20
};
KSYS_CHECK_SIZE_NX150(WindState, 0x28);

}  // namespace ksys::world
