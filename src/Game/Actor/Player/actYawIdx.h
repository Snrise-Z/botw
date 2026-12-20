#pragma once

#include <basis/seadTypes.h>

namespace uking::act {

/// A yaw index returned by the player's facing helpers. The original hands it back through a
/// hidden return slot, so the copy constructor is user-provided to keep the type an aggregate.
struct YawIdx {
    YawIdx() = default;
    YawIdx(const YawIdx& other) : value(other.value) {}
    operator u32() const { return value; }

    u32 value{};
};

}  // namespace uking::act
