#pragma once

#include "KingSystem/System/UI/seadMaskControllerWrapper.h"

// The eui UI controller that drives the on-screen cursor and buttons.
namespace eui {

class UIController : public sead::MaskControllerWrapper {
public:
    ~UIController() override;

    SEAD_RTTI_OVERRIDE(UIController, sead::MaskControllerWrapper)

    /// @return whether the box cursor is currently active. The original keeps this flag in the
    /// first byte of the controller wrapper's state; the sead base models the same word as a bit
    /// flag, so this reads its low byte.
    bool isBoxCursorActive_() const { return (*reinterpret_cast<const u8*>(&mPadTrig) & 0x2) != 0; }
};

}  // namespace eui
