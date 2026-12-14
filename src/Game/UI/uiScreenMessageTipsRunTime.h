#pragma once

#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/System/UI/uiTagProcessor.h"

namespace sead {
class Heap;
}

namespace eui {
class Animator;
}

namespace uking::ui {

/// One entry of the message-tips guide table: the id of the message to display and the name of the
/// game-data flag that records whether the guide has been seen.
struct MessageTipsGuideEntry {
    sead::SafeString message_id;  // 0x00
    sead::SafeString flag_name;   // 0x10
};

/// The runtime screen that displays the tips explaining the game's controls.
class ScreenMessageTipsRunTime : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMessageTipsRunTime, ScreenEx)

public:
    ScreenMessageTipsRunTime();
    ~ScreenMessageTipsRunTime() override;

    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onCloseEnd() override;
    const char* getLayoutName_() const override;
    ksys::ui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;

    /// Consumes a pending tip and starts showing it once the display delay has elapsed.
    void updatePendingTip();

private:
    void showTipAndMarkGuideSeen(s32 tip);

    /// Animator of the "GuideOn" part that shows the button prompt for the current tip.
    eui::Animator* mGuideOnAnimator = nullptr;  // 0x3610
    sead::CriticalSection mCriticalSection;     // 0x3618
    /// Tip requested by the manager, or -1 while there is none.
    s32 mPendingTip = -1;          // 0x3658
    bool mPendingTipFlag = false;  // 0x365c
    /// Tip that is currently being shown, or -1 while there is none.
    s32 mCurrentTip = -1;          // 0x3660
    bool mCurrentTipFlag = false;  // 0x3664
    /// How long the current tip has been displayed.
    DurationTimer mTimer{1.0f};  // 0x3668
    /// Set once the guide's "seen" flag has been written.
    bool mGuideSeenFlag = false;  // 0x3680
    /// Counts the frames until the current tip is displayed; -1 while inactive.
    s32 mDelayCounter = -1;  // 0x3684
};
KSYS_CHECK_SIZE_NX150(ScreenMessageTipsRunTime, 0x3688);

}  // namespace uking::ui
