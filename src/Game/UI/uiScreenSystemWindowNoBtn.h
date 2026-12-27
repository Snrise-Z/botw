#pragma once

#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// A notification window that can fade out without waiting for a button press.
class ScreenSystemWindowNoBtn : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenSystemWindowNoBtn, ScreenEx)

public:
    ScreenSystemWindowNoBtn();
    ~ScreenSystemWindowNoBtn() override;

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;

    void playFadeOutAnim();

private:
    eui::Animator* mFadeOutAnimator = nullptr;
    eui::Animator* mVariantAnimator = nullptr;
};
KSYS_CHECK_SIZE_NX150(ScreenSystemWindowNoBtn, 0x3620);

}  // namespace uking::ui
