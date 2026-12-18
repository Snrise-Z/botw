#include "KingSystem/System/UI/uiControl.h"

#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/uiScreenBase.h"

namespace ksys::ui {

eui::AnimButton* Control::findButtonByTag(s32 tag) {
    return mScreen->getButtonGroup()->FindButtonByTag(tag);
}

bool Control::requestOpen(bool param) {
    if (!mAnimatorIn)
        return false;

    // State encoding: 0 = idle/closed, 1/3 = open requested, 2/4 = close requested,
    // 5 = open animation running, 6 = close animation running, 7 = fully open.
    const s32 state = mState;
    const u32 close_state = static_cast<u32>(state - 2);
    const u32 open_state = static_cast<u32>(state - 1);
    if (state == 0 || (close_state <= 4u && (close_state & 1u) == 0))
        mState = param ? 1 : 3;
    else if (open_state <= 4u && (open_state & 1u) == 0)
        return false;
    return true;
}

bool Control::requestClose(bool param) {
    if (!mAnimatorIn && !mAnimatorOut)
        return false;

    const s32 state = mState;
    const u32 open_state = static_cast<u32>(state - 1);
    const u32 close_state = static_cast<u32>(state - 2);
    if (state == 7 || (open_state <= 4u && (open_state & 1u) == 0))
        mState = param ? 2 : 4;
    else if (close_state <= 4u && (close_state & 1u) == 0)
        return false;
    return true;
}

}  // namespace ksys::ui
