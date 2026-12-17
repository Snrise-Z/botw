#pragma once

#include <controller/seadMaskControllerWrapper.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// Controller wrapper that exposes the jump button as its only pad bit, so that the jump button
/// can be remapped between the B and X buttons.
class JumpButtonControllerWrapper : public sead::MaskControllerWrapper {
    // The original class passes itself as the base of its RTTI declaration, so its type info is a
    // Derive<JumpButtonControllerWrapper> object and checkDerivedRuntimeTypeInfoStatic() returns
    // true as soon as that object has been initialised.
    SEAD_RTTI_OVERRIDE(JumpButtonControllerWrapper, JumpButtonControllerWrapper)
public:
    ~JumpButtonControllerWrapper() override = default;

    /// Maps the jump button to the wrapper's only pad bit and updates the wrapper's input state.
    void calc(u32 prev_hold, bool prev_pointer_on) override;
};

KSYS_CHECK_SIZE_NX150(JumpButtonControllerWrapper, 0x218);

}  // namespace uking
