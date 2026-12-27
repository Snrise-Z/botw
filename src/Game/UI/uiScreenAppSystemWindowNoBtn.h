#pragma once

#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// Notification shown by the sensor search and album apps without a confirmation button.
class ScreenAppSystemWindowNoBtn : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenAppSystemWindowNoBtn, ScreenEx)

public:
    ScreenAppSystemWindowNoBtn();
    ~ScreenAppSystemWindowNoBtn() override;

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;

    void playAnimIfStopped();
    void openForSensorSearch();
    void openForAlbum();

private:
    enum class Mode : s32 { None, SensorSearch, Album };

    eui::Animator* mFadeOutAnimator = nullptr;
    Mode mMode = Mode::None;
};
KSYS_CHECK_SIZE_NX150(ScreenAppSystemWindowNoBtn, 0x3620);

}  // namespace uking::ui
