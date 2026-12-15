#include "KingSystem/System/UI/uiControl.h"

namespace ksys::ui {

bool Control::requestOpen(bool param) {
    if (!mAnimatorIn)
        return false;

    if (mState == 0 || (static_cast<u32>(mState) - 2 < 5 && (mState - 2) % 2 == 0))
        mState = param ? 1 : 3;
    else if (static_cast<u32>(mState) - 1 < 5 && (mState - 1) % 2 == 0)
        return false;

    return true;
}

bool Control::requestClose(bool param) {
    if (!mAnimatorIn && !mAnimatorOut)
        return false;

    if (mState == 7 || (static_cast<u32>(mState) - 1 < 5 && (mState - 1) % 2 == 0))
        mState = param ? 2 : 4;
    else if (static_cast<u32>(mState) - 2 < 5 && (mState - 2) % 2 == 0)
        return false;

    return true;
}

}  // namespace ksys::ui
