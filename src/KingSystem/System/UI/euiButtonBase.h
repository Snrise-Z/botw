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

    /// Whether the button is currently active.
    bool IsActive() const { return (mFlags >> 4) & 1; }

protected:
    u8 _28[0x12];  // 0x28

    /// Button state flags. Bit 0x10 is set while the button is active.
    u16 mFlags;  // 0x3a
};

}  // namespace eui
