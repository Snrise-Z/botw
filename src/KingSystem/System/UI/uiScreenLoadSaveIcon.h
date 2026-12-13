#pragma once

#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

// NON_MATCHING: the constructor installs the secondary vtables at different offsets inside the
// vtable group because the base classes do not declare their full virtual function set yet.
class ScreenLoadSaveIcon : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenLoadSaveIcon, ScreenBaseEx)

public:
    ScreenLoadSaveIcon();

private:
    eui::LayoutEx* mLayout = nullptr;         // 0x300
    eui::Animator* mTypeAnimator = nullptr;   // 0x308
    eui::Animator* mColorAnimator = nullptr;  // 0x310
    bool mIsSave = false;                     // 0x318
    bool mIsLoad = false;                     // 0x319
    bool mIsVisible = true;                   // 0x31a
    f32 mTimer = 0;                           // 0x31c
    f32 mTimer2 = 0;                          // 0x320
    f32 mTimer3 = 0;                          // 0x324
};
KSYS_CHECK_SIZE_NX150(ScreenLoadSaveIcon, 0x328);

}  // namespace ksys::ui
