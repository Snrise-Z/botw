#include "Game/JumpButtonControllerWrapper.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking {
namespace {

/// Default pad configuration of the wrapper: its only pad bit reports the B button.
const u32 cJumpButtonPadConfig[1] = {1u << sead::Controller::cPadIdx_B};

/// Pad configuration used when the jump button has been changed: the wrapper's only pad bit
/// reports the X button instead.
const u32 cChangedJumpButtonPadConfig[1] = {1u << sead::Controller::cPadIdx_X};

}  // namespace

void JumpButtonControllerWrapper::calc(u32 prev_hold, bool prev_pointer_on) {
    const u32* pad_config = ksys::gdt::getFlag_JumpButtonChange(false) ?
                                cChangedJumpButtonPadConfig :
                                cJumpButtonPadConfig;
    setPadConfig(1, pad_config, false);
    sead::MaskControllerWrapper::calc(prev_hold, prev_pointer_on);
}

}  // namespace uking
