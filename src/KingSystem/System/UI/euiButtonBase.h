#pragma once

#include "KingSystem/System/UI/euiControlBase.h"

// Declarations for the (not yet decompiled) eui button classes.

namespace eui {

/// Base class of every interactive button.
class ButtonBase : public ControlBase {
public:
    virtual void On();
    virtual void Off();
    virtual void Down();
    virtual void Cancel();
    virtual void ForceOff();
    virtual void ForceOn();
    virtual void ForceDown();
    virtual void SetActive(bool active);
};

}  // namespace eui
