#pragma once

#include "KingSystem/System/UI/euiButtonBase.h"

namespace eui {

/// A button with animation support.
class AnimButton : public ButtonBase {
public:
    virtual void Down() override;
    virtual void ForceOff() override;
    virtual void ForceOn() override;
    virtual void ForceDown() override;
};

}  // namespace eui
