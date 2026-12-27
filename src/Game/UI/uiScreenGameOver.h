#pragma once

#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

class ScreenGameOver : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenGameOver, ScreenEx)

public:
    ScreenGameOver();
    ~ScreenGameOver() override;

    bool isEnableControl() const override;
    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;
    void onCloseEnd() override;
    void onButtonOnStart(eui::AnimButton* button) override;
    void onButtonDownStart(eui::AnimButton* button) override;

    virtual void waitEnter();
    virtual void waitRun();
    virtual void waitLeave();
    virtual bool waitReceiveMessage(const ksys::Message& message);
    virtual void exitConfirmationEnter();
    virtual void exitConfirmationRun();
    virtual void exitConfirmationLeave();
    virtual bool exitConfirmationReceiveMessage(const ksys::Message& message);

private:
    enum class Result : s32 { Exit = 6, Continue = 7 };

    bool mFinished = false;
    Result mResult = Result::Continue;
    eui::Animator* mDeathReasonAnimator = nullptr;
    nn::ui2d::Pane* mBackgroundPane = nullptr;
};
KSYS_CHECK_SIZE_NX150(ScreenGameOver, 0x3628);

}  // namespace uking::ui
