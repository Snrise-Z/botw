#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Pane;
}

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

class HeartGauge;

/// @return the number of hearts that the given life value corresponds to.
f32 lifeToHeartCount(s32 life);

/// @return the number of hearts for the given life value, rounded up.
s32 calcHeartCountFromQuarterLife(u32 quarter_life);

/// Makes @a gauge play its pinch animation.
void playHeartGaugePinchAnim(HeartGauge* gauge);

/// The state of a single heart entry of the gauge.
enum class HeartPaneState : s32 {
    /// The pane is detached and hidden.
    Hidden = 0,
    /// An empty heart (life was lost here).
    Empty = 1,
    /// A completely full heart.
    Full = 2,
    /// An empty heart that still shows the "trace" of the lost life.
    EmptyTrace = 3,
    /// A heart that is only partially filled; rendered with the shared partial gauge.
    Partial = 4,
    /// A heart that is currently playing its "born" (appearing) animation.
    Born = 5,
};

class HeartGauge {
public:
    HeartGauge();
    virtual ~HeartGauge();

    /// Sets up the gauge on @a layout. @a is_demo is stored on the gauge and forwarded to the
    /// heart-up sounds.
    void init(eui::LayoutEx* layout, bool is_demo);

    void update(f32 dt);
    void animateValue(f32 dt);
    void updateHeartPanes();

    void setTargetValue(f32 value);
    void setDisplayedValue(f32 value);
    /// Sets the maximum rate of the gauge's ambient animation; negative values are ignored.
    void setRateMax(f32 value);

    /// @return the heart count that the gauge is animating towards.
    f32 getTargetValue() const { return mTargetValue; }
    /// Enables or disables the gauge's value animation.
    void setAnimEnabled(bool enabled) { mAnimEnabled = enabled; }
    void setMaxHearts(s32 value, bool animate);
    void setExtraHearts(s32 value);

    void playDamageAnim();
    void stopDamageAnimAtMax();
    void stopPinchAnimAtMax();
    bool isPinchAnimPlaying();
    f32 getPinchAnimFrame();
    void playPinchAnimFromFrame(f32 frame);
    void playRecoverLoopAnim();
    bool isRecoverLoopAnimPlaying();
    void stopRecoverLoopAnim(f32 frame);

    void stopHeartUpSoundIfPlaying();

private:
    friend class HeartGaugePart;

    /// A shared pane that renders one partially filled heart at a time. It is handed out by
    /// acquirePartialPane() to at most one HeartPane.
    struct PartialGaugePane {
        nn::ui2d::Pane* mPane;           // 0x00
        eui::Animator* mGaugeRatioAnim;  // 0x08
        eui::Animator* mTraceGaugeAnim;  // 0x10
        eui::Animator* mTraceColorAnim;  // 0x18
        eui::Animator* mStarAnim;        // 0x20
        s32 mHeartIndex;                 // 0x28
    };
    KSYS_CHECK_SIZE_NX150(PartialGaugePane, 0x30);

    /// A heart entry of the gauge: one pane per heart, with its own animators.
    struct HeartPane {
        nn::ui2d::Pane* mPane;           // 0x00
        nn::ui2d::Pane* mClonedPane;     // 0x08
        eui::Animator* mGaugeRatioAnim;  // 0x10
        eui::Animator* mStarAnim;        // 0x18
        eui::Animator* mTraceColorAnim;  // 0x20
        nn::ui2d::Pane* mBornPane;       // 0x28
        HeartPaneState mState;           // 0x30
        bool mIsExtraHeart;              // 0x34
        bool mShowTrace;                 // 0x35
        PartialGaugePane* mPartialPane;  // 0x38
        f32 mPartialValue0;              // 0x40
        f32 mPartialValue1;              // 0x44
    };
    KSYS_CHECK_SIZE_NX150(HeartPane, 0x48);

    /// Updates the presentation of heart entry @a pane, moving it to @a state. @a value0 and
    /// @a value1 are the partial-fill fractions used by the Partial state.
    void setHeartPaneState(HeartPane* pane, s32 index, HeartPaneState state, bool is_extra_heart,
                           bool show_trace, f32 value0, f32 value1);

    /// Returns the shared partial gauge pane that should display heart @a index, clearing the
    /// heart it was previously assigned to. Returns nullptr when no pane is available.
    [[gnu::noinline]] PartialGaugePane* acquirePartialPane(s32 index);

    eui::LayoutEx* mLayout;                  // 0x08
    HeartPane mHeartPanes[30];               // 0x10
    PartialGaugePane mPartialGaugePanes[2];  // 0x880
    eui::Animator* mPinchAnim;               // 0x8e0
    eui::Animator* mBornAnim;                // 0x8e8
    eui::Animator* mDeadAnim;                // 0x8f0
    eui::Animator* mStarAnim;                // 0x8f8
    nn::ui2d::Pane* mFullBornPane;           // 0x900
    eui::Animator* mWolfAnim;                // 0x908
    eui::Animator* mRecoverLoopAnim;         // 0x910
    eui::Animator* mDamageAnim;              // 0x918
    nn::ui2d::Pane* mInOutPane;              // 0x920
    u32 mPrevMaxHearts;                      // 0x928
    f32 mPrevDisplayedHearts;                // 0x92c
    u32 mPrevExtraHearts;                    // 0x930
    f32 mPrevDisplayedValue;                 // 0x934
    u32 mDisplayedMaxHearts;                 // 0x938
    f32 mDisplayedHearts;                    // 0x93c
    u32 mExtraHearts;                        // 0x940
    f32 mDisplayedValue;                     // 0x944
    f32 mTargetValue;                        // 0x948
    f32 mMinRate;                            // 0x94c
    f32 mRateFactor;                         // 0x950
    f32 mAnimProgress;                       // 0x954
    f32 mRateMax;                            // 0x958
    bool mAnimEnabled;                       // 0x95c
    bool mMaxHeartsIncreasing;               // 0x95d
    bool mMaxHeartsDecreasing;               // 0x95e
    bool mIsDemo;                            // 0x95f
    u32 mTargetMaxHearts;                    // 0x960
    s32 mSoundState;                         // 0x964
};
KSYS_CHECK_SIZE_NX150(HeartGauge, 0x968);

}  // namespace uking::ui
