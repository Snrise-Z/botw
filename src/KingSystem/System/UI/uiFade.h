#pragma once

#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace ksys::ui {

class Fade : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(Fade, ScreenBaseEx)

public:
    /// Starts the color animator, playing it forwards when @p forward is true and backwards
    /// otherwise. The body (0x71010a0bbc) has not been decompiled yet.
    void startColorAnimator(bool forward);

    /// Returns whether the colour animation has reached its last frame.
    s32 isColorAnimatorFinished() const;
};

}  // namespace ksys::ui
