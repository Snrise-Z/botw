#pragma once

#include <container/seadObjArray.h>
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiSlideObject.h"

namespace eui {
class AlignPane;
}

namespace uking::ui {

/// The controller help window switches between a list of controls and detailed tips.
class ScreenControllerWindow : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenControllerWindow, ScreenEx)

public:
    ScreenControllerWindow();
    ~ScreenControllerWindow() override;

    const char* getLayoutName_() const override;
    void onOpenEnd() override;
    void onCloseStart() override;

private:
    eui::Animator* mToCheckAnimator;             // 0x3610
    SlideObject* mControlButtonList;             // 0x3618
    SlideObject* mTipsList;                      // 0x3620
    SlideObject::SlideSound mTipSlideSounds[3];  // 0x3628
    bool mDeferListActivation;                   // 0x3850
    bool mCloseRequested;                        // 0x3851
    sead::FixedObjArray<s32, 29> mTipIds;        // 0x3858
    s32 mSelectedControlIndex;                   // 0x3a48
    eui::LayoutEx* mGuideA;                      // 0x3a50
    eui::LayoutEx* mGuideB;                      // 0x3a58
    eui::AlignPane* mGuideAlignPane;             // 0x3a60
};
KSYS_CHECK_SIZE_NX150(ScreenControllerWindow, 0x3a68);

}  // namespace uking::ui
