#pragma once

#include <container/seadPtrArray.h>
#include "Game/UI/uiControlGuidePart.h"
#include "Game/UI/uiPaneSlideGroupMaybe.h"
#include "Game/UI/uiPaneSlideItemMaybe.h"
#include "Game/UI/uiScreenEx.h"

namespace eui {
class CapturePane;
}

namespace uking::ui {

/// The common title, control guide and sliding panes for the four Slate apps.
class ScreenAppHome : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenAppHome, ScreenEx)

public:
    ScreenAppHome();
    ~ScreenAppHome() override;

    void openAndClearIsDownloadDemo(bool download_demo);
    bool isAppSlideSettled(f32 threshold) const;
    const char* getLayoutName_() const override;

private:
    eui::Animator* mDecideZL;                             // 0x3610
    eui::Animator* mDecideZR;                             // 0x3618
    eui::Animator* mChangeLeft;                           // 0x3620
    eui::Animator* mChangeRight;                          // 0x3628
    eui::LayoutEx* mScanningLine;                         // 0x3630
    eui::Animator* mLogoIn;                               // 0x3638
    eui::Animator* mDemoIn;                               // 0x3640
    eui::Animator* mGuidePosition;                        // 0x3648
    eui::Animator* mExposureAnimator;                     // 0x3650
    eui::Animator* mColorAnimator;                        // 0x3658
    eui::Animator* mGuideColors[6];                       // 0x3660
    nn::ui2d::Pane* mButtonZL;                            // 0x3690
    nn::ui2d::Pane* mButtonZR;                            // 0x3698
    ControlGuidePart mControlGuide;                       // 0x36a0
    sead::PtrArray<eui::CapturePane> mGuideCapturePanes;  // 0x37f8
    s32 mGuideMode;                                       // 0x3808
    s32 mSelectedApp;                                     // 0x380c
    bool mTitleUpdatePending;                             // 0x3810
    bool mIsDownloadDemo;                                 // 0x3811
    PaneSlideGroupMaybe mAppSlide;                        // 0x3818
    PaneSlideItemMaybe mAppPanes[4];                      // 0x38a0
};
KSYS_CHECK_SIZE_NX150(ScreenAppHome, 0x3940);

}  // namespace uking::ui
