#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiAnimatorSet.h"
#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {

// NON_MATCHING: the constructor, destructor and the related thunks/deleting destructor install the
// secondary vtables at different offsets inside the vtable group because the base classes do not
// declare their full virtual function set yet.
class ScreenFadeDemo : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenFadeDemo, ScreenBaseEx)

public:
    ScreenFadeDemo();
    ~ScreenFadeDemo() override;

private:
    eui::Animator* mColorAnimator = nullptr;  // 0x300
    eui::AnimatorSet mInAnimatorSet;          // 0x308
    eui::AnimatorSet mOutAnimatorSet;         // 0x328
    eui::Animator* mDemoAnimator = nullptr;   // 0x348
    s32 mState = 1;                           // 0x350
    s32 mPrevState = -1;                      // 0x354
    bool mFlag = false;                       // 0x358
};
KSYS_CHECK_SIZE_NX150(ScreenFadeDemo, 0x360);

}  // namespace ksys::ui
