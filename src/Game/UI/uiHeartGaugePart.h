#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiDurationTimer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class LayoutEx;
}  // namespace eui

namespace uking::ui {

class HeartGauge;
class HeartGaugeState;

/// The heart gauge shown on the main screen. It owns the gauge object and feeds it with the
/// life values of HeartGaugeState.
class HeartGaugePart {
public:
    HeartGaugePart();
    virtual ~HeartGaugePart();

    /// Creates the gauge from @a layout.
    void init(sead::Heap* heap, eui::LayoutEx* layout);

    void update(f32 dt);
    /// Updates the gauge for the current life values. @a keep_anim keeps the gauge's pinch
    /// animation at its current frame instead of restarting it and playing the alert sound.
    void refresh(f32 dt, bool keep_anim);
    /// Starts the gauge's open animation. With @a keep_anim the looping animation is only
    /// replaced by the plain open animation when the layout is closed or closing.
    void open(bool keep_anim);
    /// Starts the gauge's close animation. With @a keep_anim the layout is only closed when it
    /// is opening or opened.
    void close(bool keep_anim);
    /// @return whether the gauge's layout has finished opening.
    bool isOpened() const;

    /// Snaps the gauge's displayed value to its target value if an update is still pending.
    void finishPendingAnim(f32 dt);
    /// @return the frame of the gauge's pinch animation, or 0 if the gauge does not exist.
    f32 getPinchAnimFrame();

    HeartGauge* mGauge;       // 0x08
    HeartGaugeState* mState;  // 0x10
    /// Set once the gauge has been created and configured.
    bool mInitialized;  // 0x18

private:
    /// How far the heart alert animation got: 0 = no alert, 1 = waiting for the gauge to reach
    /// its target value, 2 = waiting for @a mTimer to run out.
    u8 mAlertState;        // 0x19
    u8 _1a[2];             // 0x1a
    DurationTimer mTimer;  // 0x1c
    u8 _34[0x38 - 0x34];   // 0x34

    void updateLifeValue(bool animate);
    void updateMaxHearts(bool animate);
    void updateHeartAlert();
};
KSYS_CHECK_SIZE_NX150(HeartGaugePart, 0x38);

}  // namespace uking::ui
