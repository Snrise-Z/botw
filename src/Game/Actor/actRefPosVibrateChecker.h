#pragma once

#include <basis/seadTypes.h>
#include <limits>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Stores recent reference positions and detects whether the actor has been stuck in a small
/// area. This is the data block used by the ref position vibrate checker functions; the
/// uking::action::RefPosVibrateChecker AI tree variable stores the same block after its vtable.
struct RefPosVibrateCheckerData {
    void reset() {
        mStuckTimer = mStuckTime;
        mHistoryCount = 0;
        mHistoryTimer = 0.0f;
        mMin.set(std::numeric_limits<f32>::max(), std::numeric_limits<f32>::max(),
                 std::numeric_limits<f32>::max());
        mMax.set(-std::numeric_limits<f32>::max(), -std::numeric_limits<f32>::max(),
                 -std::numeric_limits<f32>::max());
        mHistoryFull = false;
    }

    sead::Vector3f mHistory[10];  // 0x00, recorded reference positions
    f32 mStuckTimer = 10.0f;      // 0x78
    s32 mHistoryCount = 0;        // 0x7c, index of the next history entry
    f32 mHistoryTimer = 0.0f;     // 0x80, time since the last history entry
    f32 mHistoryInterval = 1.0f;  // 0x84
    f32 mStuckTime = 10.0f;       // 0x88, value mStuckTimer is reset to
    bool mHistoryFull = false;    // 0x8c
    sead::Vector3f mMin{std::numeric_limits<f32>::max(), std::numeric_limits<f32>::max(),
                        std::numeric_limits<f32>::max()};  // 0x90, bounds of the history
    sead::Vector3f mMax{-std::numeric_limits<f32>::max(), -std::numeric_limits<f32>::max(),
                        -std::numeric_limits<f32>::max()};  // 0x9c
};
KSYS_CHECK_SIZE_NX150(RefPosVibrateCheckerData, 0xa8);

/// Updates the position history and the stuck timer of @a checker with @a pos.
void updateRefPosVibrateChecker(RefPosVibrateCheckerData* checker, const sead::Vector3f& pos);

}  // namespace uking::act
