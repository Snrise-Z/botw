#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::game {

// TODO: incomplete. Only the constructor and RTTI are decompiled so far; the timer update logic
// lives in separate functions that have not been decompiled yet.
class MiniGameTimerBase {
    SEAD_RTTI_BASE(MiniGameTimerBase)

public:
    MiniGameTimerBase();
    virtual ~MiniGameTimerBase() {}

    /// Default upper bound for a mini-game timer (in milliseconds).
    static constexpr u32 cMaxTimeMs = 0x5b8d7f;

    /// Returns the current mode of the timer.
    u32 getMode() const { return mMode; }

    /// Sets the current mode of the timer.
    void setMode(u32 mode) { mMode = mode; }

private:
    ksys::Timer mTimer;  // 0x08
    u32 mMaxTimeMs;      // 0x14
    f32 mStartValue;     // 0x18
    u32 mMode;           // 0x1c
};
KSYS_CHECK_SIZE_NX150(MiniGameTimerBase, 0x20);

}  // namespace ksys::game
