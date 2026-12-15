#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Describes one of the internal buffers laid out by an animation object's InitializeArgument.
/// CalculateMemorySize() fills in mSize and mOffset; the constructor only provides defaults.
struct AnimObjBufferInfo {
    u64 mSize;       // 0x00
    u64 mAlignment;  // 0x08
    u64 mReserved;   // 0x10
    u64 mOffset;     // 0x18

    AnimObjBufferInfo() : mSize(0), mAlignment(8), mReserved(0), mOffset(static_cast<u64>(-1)) {}
};
KSYS_CHECK_SIZE_NX150(AnimObjBufferInfo, 0x20);

}  // namespace nn::g3d
