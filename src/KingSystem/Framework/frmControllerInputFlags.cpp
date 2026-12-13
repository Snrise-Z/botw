#include "KingSystem/Framework/frmController.h"

namespace ksys::frm {

Controller::InputFlags::InputFlags() {}

Controller::InputFlags::~InputFlags() {}

// NON_MATCHING: the original keeps the flag index in a stack slot and reads it back before the
// shift; ours performs one fewer redundant load.
void Controller::InputFlags::setFlag(u64 bit, bool enabled) {
    // The original stores the flag index in a stack slot rather than keeping it in a register.
    volatile u32 index = static_cast<u32>(bit);
    if (enabled)
        mFlags |= 1u << index;
    else
        mFlags &= ~(1u << index);
}

// NON_MATCHING: the original reads the flag index from the stack before the flags; ours schedules
// the flag load first.
bool Controller::InputFlags::isFlagSet(u64 bit) const {
    // The original stores the flag index in a stack slot rather than keeping it in a register.
    volatile u32 index = static_cast<u32>(bit);
    return (mFlags & (1u << index)) != 0;
}

void Controller::InputFlags::update() {}

}  // namespace ksys::frm
