#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

s32 getUiLife();
bool isPlayerPullingSword();

/// The state backing the main screen's heart gauge: it tracks the player's life values, the
/// life change flags that the gauge part acts on and the "center heart" life change sequence.
class HeartGaugeState {
    SEAD_SINGLETON_DISPOSER(HeartGaugeState)
public:
    virtual ~HeartGaugeState();

    /// The step of the heart gauge's life change sequence.
    enum class State : s32 {
        /// No life change is being displayed.
        None = 0,
        /// Waits until the demo that owns the gauge has finished.
        WaitForDemo = 1,
        /// Works out what kind of life change happened; see @a mSubState.
        DecideLifeChange = 2,
        /// The player was revived (a fairy or Zora's Grace).
        Revival = 3,
        /// Waits until the main screen's heart gauge part has been opened.
        WaitForHudPart = 4,
        /// Waits for the gauge to finish animating after a maximum life change that also
        /// changed the extra hearts; continues with WaitForGaugeAfterMaxLife.
        WaitForGaugeMaxLifeWithExtra = 5,
        /// Waits until the center heart has stopped moving, then applies the life change.
        WaitForCenterHeart = 6,
        /// Applies the life change that the sub-state describes.
        ApplyLifeChange = 7,
        /// Waits for the gauge to finish animating, then finishes or continues the sequence.
        WaitForGaugeAfterMaxLife = 8,
        /// Waits for the gauge to finish animating so that the new life can be applied.
        WaitForGaugeLife = 9,
        /// An event demo owns the gauge; waits for it to end.
        EventDemo = 10,
        /// Waits for the gauge to finish animating so that the new extra hearts can be applied.
        WaitForGaugeExtraHearts = 11,
        /// Moves the center heart without resetting its frame.
        KeepCenterHeartFrame = 12,
        /// Normal operation: the gauge follows the player's life values.
        Normal = 13,
        /// Cancels the sequence and applies the current life values.
        Cancel = 14,
        /// Not set up yet; the next update initialises the state.
        NotInitialized = 15,
    };

    /// The life change flags. They are recomputed every frame while the state is Normal.
    enum Flags : u16 {
        /// The player's life is critically low; the gauge shows its heart alert.
        Flag_HeartAlert = 1 << 0,
        /// The player lost life.
        Flag_LifeDecreased = 1 << 1,
        /// The player gained life.
        Flag_LifeIncreased = 1 << 2,
        /// The player's maximum life increased.
        Flag_MaxLifeIncreased = 1 << 3,
        /// The player's maximum life decreased.
        Flag_MaxLifeDecreased = 1 << 4,
        /// The player's extra hearts changed.
        Flag_ExtraLifeChanged = 1 << 5,
        /// The player's maximum life changed without animating the gauge.
        Flag_MaxLifeChanged = 1 << 6,
        /// The gauge must keep its recover loop animation running.
        Flag_KeepRecoverLoop = 1 << 7,
        /// The gauge must start its recover loop animation.
        Flag_PlayRecoverLoop = 1 << 8,
        /// The preview changed; the gauge part clears the preview flags when it is done.
        Flag_PreviewChanged = 1 << 10,
        /// The player's extra hearts increased.
        Flag_ExtraLifeIncreased = 1 << 11,
        /// The player lost life and the new value is a whole number of hearts.
        Flag_LifeDecreasedToWholeHeart = 1 << 12,
        /// The gauge must be refreshed.
        Flag_Refresh = 1 << 13,
    };

    void initAndRequestHeartHudOpen();
    void init();
    void update();
    void updateWithPreview();
    void updateCenterHeartSequence();
    void updateLifeChangeFlags();
    void updateCenterHeartGaugeDemoScreen();

    /// Sets the display flags the heart gauge starts the game with.
    void setInitialDisplayFlags();

    /// Updates the gauge's life, maximum life and extra life from the current values.
    void syncLifeValues();

    /// The preview flags. A committed change waits for the gauge to handle it.
    enum PreviewFlag : u8 {
        PreviewFlag_LifeIncreased = 1 << 0,
        PreviewFlag_Committed = 1 << 1,
        PreviewFlag_ChangePending = 1 << 2,
        PreviewFlag_ChangeNotified = 1 << 3,
        /// Set once the preview values have been synced into the gauge.
        PreviewFlag_Synced = 1 << 4,
    };

    /// The number of heart rows the gauge shows above the first one; the faces are laid out
    /// 15 per row, so this is 0 while the player has at most 15 hearts.
    u32 mExtraHeartRows;  // 0x28
    /// The player's current life, in quarter hearts.
    u32 mLife;  // 0x2c
    /// The player's maximum life, in quarter hearts.
    u32 mMaxLife;  // 0x30
    /// The player's extra hearts, in quarter hearts.
    u32 mExtraLife;  // 0x34
    u16 mFlags;      // 0x38
    /// Set once the heart alert sound has been played for the current life values.
    bool mHeartAlertSoundPlayed;  // 0x3a
    u8 _3b;                       // 0x3b
    State mState;                 // 0x3c
    /// What kind of life change the sequence is handling.
    s32 mSubState;           // 0x40
    u32 mSequenceStartLife;  // 0x44
    /// Set by the gauge part once the gauge has finished its pending animation.
    u8 mAnimFinished;     // 0x48
    u8 mMoveCenterHeart;  // 0x49
    /// Set while the gauge shows the snapshot values instead of the live ones.
    bool mSnapshotActive;  // 0x4a
    u8 _4b;                // 0x4b
    /// The life values stored when the snapshot was taken (in quarter hearts).
    s32 mSnapshotLife;       // 0x4c
    s32 mSnapshotMaxLife;    // 0x50
    s32 mSnapshotExtraLife;  // 0x54
    /// The life that the preview adds on top of the snapshot (in quarter hearts).
    s32 mLifeGainPreview;       // 0x58
    s32 mExtraLifeGainPreview;  // 0x5c
    /// Set while a previewed life gain has not been committed yet.
    bool mLifeGainPreviewChanged;  // 0x60
    /// Preview flags; see @a PreviewFlag.
    u8 mPreviewFlags;   // 0x61
    u8 mHeartHudState;  // 0x62
    /// Display flags set by setInitialDisplayFlags.
    u8 mDispFlags;  // 0x63
    u8 _64[0x04];   // 0x64
    /// The Wolf Link gauge's life values (in quarter hearts).
    s32 mWolfLinkLife;     // 0x68
    s32 mWolfLinkMaxLife;  // 0x6c
    u16 mWolfLinkFlags;    // 0x70
    /// Whether the Wolf Link gauge has been created and is following the Wolf Link life.
    bool mWolfLinkGaugeActive;  // 0x72
    u8 _73[0x05];               // 0x73
};
KSYS_CHECK_SIZE_NX150(HeartGaugeState, 0x78);

/// Updates the Wolf Link heart gauge state of @a state.
void updateWolfLinkHeartGaugeState(HeartGaugeState* state);

/// Stops the heart-up sounds of all heart gauges.
void stopAllHeartUpSounds();

}  // namespace uking::ui
