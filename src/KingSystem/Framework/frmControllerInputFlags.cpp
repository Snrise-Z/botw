#include "KingSystem/Framework/frmController.h"

namespace ksys::frm {

Controller::InputFlags::InputFlags() {}

Controller::InputFlags::~InputFlags() {}

// NON_MATCHING: the original keeps the flag index in a stack slot and merges the two stores
// into one; the shift result is computed in a different register.
void Controller::InputFlags::setFlag(u64 bit, bool enabled) {
    const u32 mask = 1u << static_cast<u32>(bit);
    if (enabled)
        mFlags |= mask;
    else
        mFlags &= ~mask;
}

// NON_MATCHING: the original keeps the flag index in a stack slot.
bool Controller::InputFlags::isFlagSet(u64 bit) const {
    return (mFlags & (1u << static_cast<u32>(bit))) != 0;
}

void Controller::InputFlags::update() {}

}  // namespace ksys::frm
