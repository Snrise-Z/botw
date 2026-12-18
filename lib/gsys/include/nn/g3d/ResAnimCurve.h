#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class AnimFrameCache;

/// Partial model of a g3d animation curve. Only what gsys needs to walk the curve array is
/// declared; the remaining fields are unnamed.
class ResAnimCurve {
public:
    /// Evaluates the curve at the given frame and returns the result as an integer.
    s32 EvaluateInt(f32 frame, AnimFrameCache* frame_cache) const;

    /// The frames of the keys of the curve.
    const f32* mFrameArray;  // 0x00
    u8 _08[0x8];             // 0x08
    /// The flags that describe how the curve interpolates between its keys.
    u16 mFlags;  // 0x10
    /// The number of keys of the curve.
    u16 mKeyCount;  // 0x12
    u8 _14[0x4];    // 0x14
    /// The frame range the curve is defined over.
    f32 mStartFrame;  // 0x18
    f32 mEndFrame;    // 0x1c
    u8 _20[0x4];      // 0x20
    /// The value that is added to every evaluation of the curve.
    s32 mBaseValue;  // 0x24
    u8 _28[0x8];     // 0x28
};
KSYS_CHECK_SIZE_NX150(ResAnimCurve, 0x30);

}  // namespace nn::g3d
