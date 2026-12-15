#include "Game/UI/uiPaneTouchChecker.h"

#include <gfx/seadColor.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiBoundingEx.h"

namespace uking::ui {

static const sead::Color4f sDebugArrowColor(1.0f, 0.0f, 1.0f, 1.0f);

// NON_MATCHING: the constant debug colour is placed in a different read-only constant and the
// argument setup is scheduled differently; the drawn positions, the colour and the flag checks are
// identical.
void updatePaneTouchDebugArrows(PaneTouchChecker* checker) {
    // The labels for the debug arrows (up, down, left, right, stop), kept for the original's
    // static initialization; the formatted debug text itself is a no-op.
    static const sead::SafeString sDirectionNames[5] = {"上", "下", "左", "右", "止"};

    if (!checker->mWasTouchActive)
        checker->mDebugCounter = 0;

    if (checker->mDebugDrawEnabled) {
        const sead::Vector2f size(5.0f, 5.0f);
        drawDebugPointCoords(checker->mDragPos, checker->mScreen, sDebugArrowColor, true, false,
                             size, 3.0f, 1.5f);
        drawDebugPointCoords(checker->mTouchPosMaybe, checker->mScreen, sDebugArrowColor, true,
                             false, size, 3.0f, 1.5f);
        drawDebugPointCoords(checker->mDragOrigin, checker->mScreen, sDebugArrowColor, true, false,
                             size, 3.0f, 1.5f);
    }
}

}  // namespace uking::ui
