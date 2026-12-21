#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A timer that runs for a fixed duration and reports when it has finished.
class DurationTimer : public ksys::Timer {
public:
    DurationTimer() = default;
    explicit DurationTimer(f32 threshold) : mThreshold(threshold) {}

    f32 mDuration = 0;      // 0x0c
    f32 mThreshold = 0;     // 0x10
    bool mOneShot = false;  // 0x14
};
KSYS_CHECK_SIZE_NX150(DurationTimer, 0x18);

/// Starts the timer, making it run for the given number of seconds.
void initDurationTimerSeconds(DurationTimer* timer, f32 seconds);

/// Sets the duration of the timer to @a seconds. The duration is stored in frames (30 per second).
void setDurationTimerSeconds(DurationTimer* timer, f32 seconds);

/// Advances the timer.
void updateDurationTimer(DurationTimer* timer);

/// Restarts the timer from the beginning without changing its duration.
void resetDurationTimer(DurationTimer* timer);

/// Runs the timer to the end of its duration immediately.
void resetDurationTimerToEnd(DurationTimer* timer);

/// Returns whether the timer has run to the end of its duration.
bool isDurationTimerFinished(DurationTimer* timer);

/// Advances the timer and returns whether it has just finished.
bool updateDurationTimerAndCheckEnded(DurationTimer* timer);

/// Returns whether @a timer has run to the end of its duration, clearing its one-shot flag.
/// The body (0x7100a82c68) has not been decompiled yet; only its signature is known.
bool checkDurationTimerEnded(DurationTimer* timer);

/// Returns how far the timer has progressed, from 0 to 1.
f32 getDurationTimerProgressRate(const DurationTimer* timer);

}  // namespace uking::ui
