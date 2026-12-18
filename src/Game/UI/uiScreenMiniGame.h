#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The mini-game screen: shows a timer and the counters of the current mini-game (golf count,
/// target count, flying distance and check point count) as well as the race result.
class ScreenMiniGame : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMiniGame, ScreenEx)

public:
    /// The parts of the screen, in the order of the part layout names.
    enum PartId : s32 {
        /// The timer display ("Pa_Timer_00").
        Part_Timer = 0,
        /// The golf count ("Pa_Golf_00").
        Part_Golf = 1,
        /// The target count ("Pa_Mato_00").
        Part_Target = 2,
        /// The flying distance ("Pa_Distance_00").
        Part_Distance = 3,
        /// The check point count ("Pa_CheckPoint_00").
        Part_CheckPoint = 4,
        /// The "finish" banner ("Pa_Finish_00").
        Part_Finish = 5,
        /// The race result ("Pa_NewRecord_00").
        Part_NewRecord = 6,
        /// The number of parts.
        NumParts,
    };

    ScreenMiniGame();
    ~ScreenMiniGame() override;

    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onCloseStart() override;

    const char* getLayoutName_() const override;

    /// Opens the part with the given index. If the part is still closed, its open animation is
    /// started; @a use_loop_anim selects the loop animation instead of the regular one.
    /// @return whether the part exists and is opening or open.
    bool openPart(s32 part, bool use_loop_anim);
    /// Closes the part with the given index and clears its bit in the open part mask.
    /// @return whether the part exists.
    bool closePart(s32 part);
    /// @return whether the part with the given index is fully open.
    bool isPartOpened(s32 part) const;

    /// Stores @a key as the golf count key and shows the flag's value in the golf count part.
    void setGolfCountKeyAndRefresh(const sead::SafeString& key);
    /// Stores @a key as the target count key and shows the flag's value in the target count part.
    void setNumTargetsKeyAndRefresh(const sead::SafeString& key);
    /// Stores @a key as the flying distance key and shows the flag's value in the distance part.
    void setFlyDistanceKeyAndRefresh(const sead::SafeString& key);
    /// Stores @a key as the check point key and shows the flag's value in the check point part.
    void setCheckPointKeyAndRefresh(const sead::SafeString& key);
    /// Sets the check point part's "Type" animation to @a frame, clamped to the animation's range.
    void setCheckPointAnimFrame(s32 frame);
    /// Shows @a result in the race result part and plays the matching sound.
    void setRaceResult(s32 result);

    /// Plays the timer part's move animation.
    void playMoveAnim();

private:
    /// Creates the result part's "Type" animation and assigns the good/failed result messages.
    void setupResultTextWidgets();
    /// Shows the current value of the timer in the timer part.
    void updateTimerDisplay();
    /// Refreshes the target count part if its flag was copied.
    void updateNumTargetsCounter();
    /// Refreshes the check point part if its flag was copied.
    void updateCheckPointCounter();

    eui::LayoutEx* mPartLayouts[NumParts];  // 0x3610
    /// The "TimerMove" animation of the screen's root layout.
    eui::Animator* mTimerMoveAnim;  // 0x3648
    /// Bit @a part is set while the part is requested to be open.
    u16 mOpenPartMask;  // 0x3650
    /// The "State" animation of the timer part.
    eui::Animator* mTimerStateAnim;  // 0x3658
    /// The current value of the mini-game timer, in milliseconds.
    u64 mTimerMs;  // 0x3660
    /// Whether updateTimerDisplay drives the timer part's "State" animation.
    bool mPlayTimerStateAnim;  // 0x3668
    /// The golf count that was displayed last.
    s32 mGolfCountPrev;  // 0x366c
    /// The game data flag that the golf count is read from.
    sead::SafeString mGolfCountKey;  // 0x3670
    /// The "CountUp" animation of the target count part.
    eui::Animator* mNumTargetsCountUpAnim;  // 0x3680
    /// The "Mode" animation of the target count part.
    eui::Animator* mNumTargetsModeAnim;  // 0x3688
    /// The target count that was displayed last.
    s32 mNumTargetsPrev;  // 0x3690
    /// The game data flag that the target count is read from.
    sead::SafeString mNumTargetsKey;  // 0x3698
    /// The flying distance that was read from #mFlyDistanceKey.
    f32 mFlyDistance;  // 0x36a8
    /// The game data flag that the flying distance is read from.
    sead::SafeString mFlyDistanceKey;  // 0x36b0
    /// The check point count that was displayed last.
    s32 mCheckPointPrev;  // 0x36c0
    /// The game data flag that the check point count is read from.
    sead::SafeString mCheckPointKey;  // 0x36c8
    /// The "CountUp" animation of the check point part.
    eui::Animator* mCheckPointCountUpAnim;  // 0x36d8
    /// The "Type" animation of the check point part.
    eui::Animator* mCheckPointTypeAnim;  // 0x36e0
    /// The "Type" animation of the race result part.
    eui::Animator* mNewRecordTypeAnim;  // 0x36e8
};
KSYS_CHECK_SIZE_NX150(ScreenMiniGame, 0x36f0);

}  // namespace uking::ui
