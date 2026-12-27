#include "Game/Scene/ButtonComboChecker.h"

#include <controller/seadController.h>

namespace uking {

ButtonComboChecker::ButtonComboChecker() = default;

ButtonComboChecker::~ButtonComboChecker() {
    mController = nullptr;
}

void ButtonComboChecker::setupPadCombo(sead::Controller* controller, u32 mask, u8 count,
                                       u8 frame_limit) {
    mController = controller;
    mComboMask = mask;
    mRequiredCount = count;
    mFrameLimit = frame_limit;
    mElapsedFrames = 0;
    mComboCount = 0;
}

void ButtonComboChecker::resetPadCombo() {
    mComboMask = 0xffffffff;
    mController = nullptr;
    mTriggeredButtons = 0;
    mFrameLimit = 0;
    mElapsedFrames = 0;
    mComboCount = 0;
}

void ButtonComboChecker::updatePadComboCounter() {
    if (!mController)
        return;

    // Expiry resets the repetition count but keeps any partially entered combination.
    if (++mElapsedFrames >= mFrameLimit) {
        mElapsedFrames = 0;
        mComboCount = 0;
    }

    // Every trigger counts, including extra buttons that prevent an exact match.
    for (s32 i = 0; i < 32; ++i) {
        const u32 button = 1u << i;
        if (mComboMask && mController->isTrig(button))
            mTriggeredButtons |= button;
    }

    if (mTriggeredButtons == mComboMask) {
        mTriggeredButtons = 0;
        ++mComboCount;
    }
}

bool ButtonComboChecker::isPadComboComplete() const {
    return mController && mRequiredCount == mComboCount;
}

}  // namespace uking
