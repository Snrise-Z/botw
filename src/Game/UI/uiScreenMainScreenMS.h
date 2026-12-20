#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiHeartGauge.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
}

namespace eui {
class Animator;
}  // namespace eui

namespace uking::ui {

/// The main screen shown while the Master Sword's trial (the "one-hit obliterator" challenge's
/// full-size HUD) is active. It follows the player's life with a single heart gauge and plays the
/// screen's blur-in animation when the challenge demo asks for it.
class ScreenMainScreenMS : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMainScreenMS, ScreenEx)

public:
    ScreenMainScreenMS();
    ~ScreenMainScreenMS() override;

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onCloseStart() override;

    /// Sets the gauge to the player's current and maximum life and stops the center heart
    /// animation at the resulting heart count.
    void refreshHeartGauge();

    /// Plays the blur-in animation forwards.
    void playBlurIn();

    /// Plays the blur-in animation in reverse.
    void playBlurInReverse();

private:
    /// Tracks whether the gauge pane still has to be moved onto the center heart's position.
    enum class PaneState : u8 {
        Idle = 0,
        /// The gauge was refreshed; the pane is moved on the following update.
        MovePending = 1,
        /// Moves the pane to the center heart's position and returns to @a Idle.
        Move = 2,
    };

    eui::Animator* mBlurInAnimator = nullptr;       // 0x3610
    eui::Animator* mCenterHeartAnimator = nullptr;  // 0x3618
    HeartGauge* mHeartGauge = nullptr;              // 0x3620
    nn::ui2d::Pane* mHeartGaugePane = nullptr;      // 0x3628
    PaneState mPaneState = PaneState::Idle;         // 0x3630
};
KSYS_CHECK_SIZE_NX150(ScreenMainScreenMS, 0x3638);

}  // namespace uking::ui
