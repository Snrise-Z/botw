#pragma once

#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// Pause menu confirmation shown before using an item at full capacity.
class ScreenPauseMenuMantan : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenPauseMenuMantan, ScreenEx)

public:
    ScreenPauseMenuMantan();
    ~ScreenPauseMenuMantan() override;

    void openWithMode(s32 text_mode, s32 choice);
    static s32 takeResultChoice();

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onButtonDownStart(eui::AnimButton* button) override;
    void onButtonDownEnd(eui::AnimButton* button) override;
    bool isEnableControl() const override;

private:
    static constexpr s32 CancelTag = 0x89;
    static constexpr s32 ConfirmTag = 0x8a;
    static constexpr s32 CancelChoice = 4;
    static constexpr s32 NoChoice = 5;
    static s32 sResultChoice;

    void updateTextForMode(s32 mode);
    void updateButtonLabelForMode(s32 tag, s32 mode);

    s32 mConfirmChoice = NoChoice;  // 0x3610
};
KSYS_CHECK_SIZE_NX150(ScreenPauseMenuMantan, 0x3618);

}  // namespace uking::ui
