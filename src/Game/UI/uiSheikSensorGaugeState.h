#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiDurationTimer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// The Sheikah Sensor gauge displayed on the UI.
class SheikSensorGaugeState {
    SEAD_SINGLETON_DISPOSER(SheikSensorGaugeState)
    SheikSensorGaugeState() = default;

public:
    class DemoState {
    public:
        virtual ~DemoState() = default;

        s32 mFrameCount = 0;  // 0x08
        s32 mFrameEnd = 0;    // 0x0c
    };
    KSYS_CHECK_SIZE_NX150(DemoState, 0x10);

    class TargetState {
    public:
        virtual ~TargetState() = default;

        s32 mTarget = 2;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(TargetState, 0x10);

    virtual ~SheikSensorGaugeState();

    /// Returns whether the gauge currently has a target set.
    bool isTargetSet() const;

    /// Initialises the gauge's timers and resets the XLink global properties.
    void initTimers();

    /// Copies the current target from the map app and refreshes the target's actor name.
    void syncTarget(bool force);

    /// Marks the gauge as needing a reset if the target changed.
    void checkTargetChanged();

    /// Marks the gauge as needing a reset if the target changed.
    void markDirtyIfTargetChanged();

    /// Clears the target and resets the gauge ratio.
    void clearTarget();

    /// Writes the Sheikah Sensor's slot 0 actor name to @a out.
    void getSheikSensorSlot0ActorName(sead::FixedSafeString<64>* out) const;

private:
    bool mAnimState = false;        // 0x28
    bool mIsTargetSet = false;      // 0x29
    bool mPrevIsTargetSet = false;  // 0x2a
    bool _2b = false;               // 0x2b
    bool mTimerRunning = false;     // 0x2c
    u8 _2d[3];                      // 0x2d

    DurationTimer mTimerA{1.0f};  // 0x30
    f32 mTimerASeconds = 0.5f;    // 0x48
    f32 mRatio = 1.0f;            // 0x4c
    f32 mMaxDistance = 300.0f;    // 0x50
    bool mEnabled = true;         // 0x54
    u8 _55[3];                    // 0x55

    DurationTimer mTimerB{1.0f};  // 0x58
    f32 mTimerBSeconds = 3.0f;    // 0x70
    s32 mDemoType = 1;            // 0x74

    DemoState mDemo;                  // 0x78
    bool mResetRequested = false;     // 0x88
    u8 _89[7];                        // 0x89
    TargetState mTargetState;         // 0x90
    sead::FixedSafeString<64> mName;  // 0xa0
};
KSYS_CHECK_SIZE_NX150(SheikSensorGaugeState, 0xf8);

}  // namespace uking::ui
