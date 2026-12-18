#pragma once

#include <limits>

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Caches the key frame a curve was last evaluated at so that consecutive evaluations at nearby
/// frames can reuse the lookup instead of searching the keys again.
class AnimFrameCache {
public:
    /// A fresh cache is empty: its lower bound is positive infinity, which is greater than any
    /// frame that can be evaluated, so the first evaluation always searches the keys.
    AnimFrameCache() : mLowerFrame(std::numeric_limits<f32>::infinity()) {}

    /// The frame of the key whose value was cached.
    f32 mLowerFrame;  // 0x00
    /// The frame of the key after mKeyIndex, which bounds the cached key from above.
    f32 mUpperFrame;  // 0x04
    /// The index of the key the cached value belongs to.
    s32 mKeyIndex;  // 0x08
};
KSYS_CHECK_SIZE_NX150(AnimFrameCache, 0xc);

}  // namespace nn::g3d
