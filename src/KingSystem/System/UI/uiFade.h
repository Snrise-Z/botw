#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace ksys::ui {

/// The fade screen, which also carries the tips message display.
class Fade : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(Fade, ScreenBaseEx)

public:
    /// Starts the color animator, playing it forwards when @p forward is true and backwards
    /// otherwise. The body (0x71010a0bbc) has not been decompiled yet.
    void startColorAnimator(bool forward);

    /// Returns whether the colour animation has reached its last frame.
    s32 isColorAnimatorFinished() const;

    /// Fields that no decompiled function touches yet.
    u8 _300[0xa10 - 0x300];  // 0x300
    /// The number of tips that the screen has shown since it was opened.
    s32 mNumShownTips;  // 0xa10
};

}  // namespace ksys::ui
