#pragma once

#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

class ScreenAmiiboWindow : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenAmiiboWindow, ScreenEx)

public:
    ScreenAmiiboWindow();
    ~ScreenAmiiboWindow() override;

    bool isEnableControl() const override;
    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;
    void onCloseEnd() override;
    void onButtonDownStart(eui::AnimButton* button) override;
    void onButtonDownEnd(eui::AnimButton* button) override;

private:
    enum class Result : s32 { Cancel = 1, Acknowledge = 2, Back = 3, None = 4 };
    enum class Mode : s32 { Information, Enable, Disable, None };

    Result mResult = Result::None;
    Mode mMode = Mode::None;
    eui::LayoutEx* mWindowLayout = nullptr;
    eui::LayoutEx* mInfoButtonLayout = nullptr;
    eui::LayoutEx* mAcknowledgementButtonLayout = nullptr;
    eui::LayoutEx* mCancelButtonLayout = nullptr;
    eui::LayoutEx* mConfirmButtonLayout = nullptr;
    eui::AnimButton* mInfoButton = nullptr;
    eui::AnimButton* mAcknowledgementButton = nullptr;
    eui::AnimButton* mCancelButton = nullptr;
    eui::AnimButton* mConfirmButton = nullptr;
    eui::AnimButton* mAcceptTarget = nullptr;
    eui::AnimButton* mCancelTarget = nullptr;
    eui::Animator* mWindowTypeAnimator = nullptr;
    eui::Animator* mConfirmationAnimator = nullptr;
    eui::Animator* mOptionAnimator = nullptr;
    bool mAcceptPending = false;
    bool mCancelPending = false;
    bool mApplyOptionChange = false;
    bool mWasEnabled = false;
};
KSYS_CHECK_SIZE_NX150(ScreenAmiiboWindow, 0x3690);

}  // namespace uking::ui
