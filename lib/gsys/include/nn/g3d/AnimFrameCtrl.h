#pragma once

#include <basis/seadTypes.h>

namespace nn::g3d {

/// Partial model of a g3d animation frame controller. Only the members used by gsys are declared.
class AnimFrameCtrl {
public:
    /// Callback that computes the next frame of a looping animation.
    using PlayCallback = f32 (*)(f32, f32, f32, void*);

    static f32 PlayLoop(f32 start, f32 end, f32 rate, void* arg);
    static f32 PlayOneTime(f32 start, f32 end, f32 rate, void* arg);

    u8 _00[0x10];            // 0x00
    PlayCallback mCallback;  // 0x10
    u8 _18[0x8];             // 0x18
};

}  // namespace nn::g3d
