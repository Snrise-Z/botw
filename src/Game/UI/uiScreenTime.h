#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// Displays the current in-game time, updating the text only when it changes.
class ScreenTime : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenTime, ScreenEx)

public:
    ScreenTime();
    ~ScreenTime() override;

    const char* getLayoutName_() const override;
    void onUpdate() override;

private:
    sead::FixedSafeString<128> mDisplayedTime;  // 0x3610
};
KSYS_CHECK_SIZE_NX150(ScreenTime, 0x36a8);

}  // namespace uking::ui
