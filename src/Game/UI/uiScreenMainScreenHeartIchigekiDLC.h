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

/// The heart gauge shown on the main screen during the one-hit obliterator challenge. It follows
/// the player's life and moves the gauge onto the center heart's position.
class ScreenMainScreenHeartIchigekiDLC : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMainScreenHeartIchigekiDLC, ScreenEx)

public:
    ScreenMainScreenHeartIchigekiDLC();
    ~ScreenMainScreenHeartIchigekiDLC() override;

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onCloseStart() override;

    /// Sets the gauge to the player's current and maximum life and stops the center heart
    /// animation at the resulting heart count.
    void refreshHeartGauge();

    /// Makes the gauge play its heart alert (pinch) animation.
    void playHeartAlert();

private:
    /// Tracks whether the gauge pane still has to be moved onto the center heart's position.
    enum class PaneState : u8 {
        Idle = 0,
        /// The gauge was refreshed; the pane is moved on the following update.
        MovePending = 1,
        /// Moves the pane to the center heart's position and returns to @a Idle.
        Move = 2,
    };

    eui::Animator* mCenterHeartAnimator = nullptr;  // 0x3610
    HeartGauge* mHeartGauge = nullptr;              // 0x3618
    nn::ui2d::Pane* mHeartGaugePane = nullptr;      // 0x3620
    PaneState mPaneState = PaneState::Idle;         // 0x3628
};
KSYS_CHECK_SIZE_NX150(ScreenMainScreenHeartIchigekiDLC, 0x3630);

}  // namespace uking::ui
