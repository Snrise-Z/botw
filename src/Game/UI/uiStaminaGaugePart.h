#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/UI/uiDurationTimer.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
template <typename R>
class IDelegateR;
}  // namespace sead

namespace eui {
class Animator;
class CapturePane;
class TraceGaugeControl;
}  // namespace eui

namespace uking::ui {

/// One of the stamina gauges of the main screen: either the main stamina wheel or the extra
/// stamina wheel. The subclasses provide the stamina values, the gauge range and the visibility
/// rules; this class drives the gauge control and the gauge's animators.
class StaminaGaugePart {
    SEAD_RTTI_BASE(StaminaGaugePart)

public:
    StaminaGaugePart();
    virtual ~StaminaGaugePart();

    /// Sets up the gauge for the layout and the heap it was built with.
    virtual void init(sead::Heap* heap, eui::LayoutEx* layout);

    /// @return the number of ring panes ("N_Capture_xx") the gauge's layout contains.
    virtual s32 getCapturePaneCount() const;
    /// @return the stamina value the gauge displays.
    virtual f32 getValue() const = 0;
    /// @return the maximum stamina value.
    virtual f32 getMaxValue() const = 0;
    /// @return the stamina value that corresponds to a completely full gauge.
    virtual f32 getGaugeRange() const = 0;
    /// @return the frame rate the size animation plays at for the given maximum stamina value.
    virtual f32 calcSizeAnimRate(f32 max_value) const = 0;
    /// @return whether the gauge should be shown.
    virtual bool shouldShow() const = 0;
    /// Hook called every frame, right after the gauge control has been updated.
    virtual void onUpdateHook();
    /// Hook called when the gauge's layout starts opening.
    virtual void onOpenHook();

    /// Updates the value the gauge fills up to.
    void setTargetValue(f32 value);
    /// Updates the value the gauge traces behind the fill.
    void setTraceValue(f32 value);
    /// Enables or disables tracing.
    void setTracing(bool tracing);
    /// @return whether the gauge is currently tracing.
    bool isTracing() const;
    /// Moves the gauge's fill to the tracing value.
    void snapTargetToTraceValue();

    /// Advances the gauge's state machine by one frame.
    void update();
    /// Follows the player's stamina value, which is the gauge's regular state.
    void stateTrackValue();
    /// Gauge state that plays the extra energy recovery animation.
    bool stateExtraEnergyUp();
    /// Stops tracing if the tracing value has reached the value it was chasing.
    void finishTracingWhenReached();
    /// Ends the demo state that the gauge is showing, if any, and returns to tracking the value.
    void returnToTrackState();
    /// Resets every displayed value to the player's current stamina value.
    void resyncToCurrentValue();

    /// Closes the gauge's layout and hides its pane.
    void closeAndResetLayout();
    /// Starts closing the gauge's layout; @a force restarts the close animation.
    void startCloseAnim(bool force);

    /// Updates the maximum stamina value and the size animation that goes with it.
    void setMaxValueAndSizeAnim(f32 max_value);

    /// @return whether a stamina decrease from @a prev to @a cur is fast enough to be shown as
    /// damage (the gauge then keeps showing the lost part of the gauge for a while).
    bool shouldPlayDamageOnDecrease(f32 prev, f32 cur) const;

    /// Updates the gauge's layout animators for the player's current stamina state.
    void updatePlayerStateAnims();
    /// Updates the "speed" animators that play while stamina is being drained.
    void updateSpeedAnims(f32 value, f32 decrease);

    /// Moves the gauge's root pane to @a translate.
    void setPaneTranslate(const sead::Vector2f& translate);
    /// Sets the alpha of the gauge's root pane.
    void setPaneAlpha(u8 alpha);
    /// Scales the gauge's root pane uniformly by @a scale.
    void setPaneScale(f32 scale);

    /// Stops the state animator at its first or last frame.
    void setStateAnimAtMax(bool at_max);
    /// Stops the shortage animator at its first or last frame.
    void setShortageAnimAtMax(bool at_max);

    /// Shows the gauge: opens the layout, restarting the open animation when @a force is set, and
    /// resynchronizes the displayed value when @a resync is set.
    void show(bool force, bool resync);

    /// @return how many stamina wheels the gauge represents for the current maximum value.
    s32 getRingCount() const;

    void playDamageAnim();
    void playRecoverLoopAnim();
    bool isRecoverLoopAnimPlaying() const;
    f32 getRecoverLoopAnimFrame() const;
    void stopRecoverLoopAnim(f32 frame);

private:
    friend class ScreenMainScreen3D;

    /// Opens or closes the gauge's layout depending on whether the gauge should be shown.
    void updateLayoutVisibility();

    /// @return whether the gauge's layout is playing its open animation or has finished opening.
    bool isOpenedOrOpening() const {
        return mLayout && (mLayout->mAnimState == 1 || mLayout->mAnimState == 2);
    }
    /// @return whether the gauge's layout has finished opening.
    bool isOpened() const { return mLayout && mLayout->mAnimState == 2; }
    /// @return whether the gauge's layout is closed or is playing its close animation.
    bool isClosedOrClosing() const {
        return !mLayout || mLayout->mAnimState == 0 || mLayout->mAnimState == 3;
    }
    /// @return whether the gauge's layout is fully closed.
    bool isClosed() const { return !mLayout || mLayout->mAnimState == 0; }

protected:
    eui::LayoutEx* mLayout = nullptr;             // 0x08
    eui::TraceGaugeControl* mGauge = nullptr;     // 0x10
    eui::Animator* mSizeAnim = nullptr;           // 0x18
    eui::Animator* mColorAnim = nullptr;          // 0x20
    eui::Animator* mDamageAnim = nullptr;         // 0x28
    eui::Animator* mFullAnim = nullptr;           // 0x30
    eui::Animator* mSpeedOnAnim = nullptr;        // 0x38
    eui::Animator* mStateAnim = nullptr;          // 0x40
    eui::Animator* mSpeedAnim = nullptr;          // 0x48
    eui::Animator* mShortageAnim = nullptr;       // 0x50
    eui::Animator* mRecoverLoopAnim = nullptr;    // 0x58
    sead::PtrArray<eui::CapturePane> mRingPanes;  // 0x60
    /// Timer that delays the damage animation while the stamina is drained.
    DurationTimer mTimer{1.0f};  // 0x70
    /// Maximum stamina value the size animation was last set up for.
    f32 mPrevMaxValue = 0;  // 0x88
    f32 mMaxValue = 0;      // 0x8c
    /// The stamina value the gauge currently displays.
    f32 mValue = 0;      // 0x90
    f32 mPrevValue = 0;  // 0x94
    /// The stamina value the gauge keeps showing as damage after a rapid decrease.
    f32 mDamageValue = 0;  // 0x98
    /// Whether the lost part of the gauge is currently shown.
    bool mShowingDamage = false;  // 0x9c
    /// One-frame override flags that the subclasses read in shouldShow() and onOpenHook(). Both
    /// are cleared at the end of every update.
    bool mSuppressShow = false;    // 0x9d
    bool mSkipValueCheck = false;  // 0x9e
    /// The gauge's current state, a member function that is called once per update.
    void (StaminaGaugePart::*mState)() = nullptr;  // 0xa0
    /// The delegate that steps the demo the gauge is showing, if any.
    sead::IDelegateR<bool>* mDemoDelegate = nullptr;  // 0xb0
};
KSYS_CHECK_SIZE_NX150(StaminaGaugePart, 0xb8);

}  // namespace uking::ui
