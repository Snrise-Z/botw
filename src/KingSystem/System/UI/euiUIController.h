#pragma once

#include <controller/seadControllerWrapperBase.h>

// Declaration for the (not yet decompiled) eui UI controller that drives the on-screen cursor and
// buttons.
//
// The real class derives from sead::MaskControllerWrapper, which the sead headers in this
// repository do not declare; deriving from ControllerWrapperBase is enough for the code that
// registers the controller with the input system.

namespace eui {

class UIController : public sead::ControllerWrapperBase {
public:
    ~UIController() override;

    /// @return whether the box cursor is currently active. The original keeps this flag in the
    /// first byte of the controller wrapper's state; the sead base models the same word as a bit
    /// flag, so this reads its low byte.
    bool isBoxCursorActive_() const { return (*reinterpret_cast<const u8*>(&mPadTrig) & 0x2) != 0; }
};

}  // namespace eui
