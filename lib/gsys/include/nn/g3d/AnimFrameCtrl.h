#pragma once

#include <basis/seadTypes.h>

namespace nn::g3d {

/// Partial model of a g3d animation frame controller. Only the members used by gsys are declared.
class AnimFrameCtrl {
public:
    /// Callback that computes the next frame of a looping animation.
    using PlayCallback = f32 (*)(f32, f32, f32, void*);

    static f32 PlayLoop(f32 frame, f32 start, f32 end, void* arg);
    static f32 PlayOneTime(f32 frame, f32 start, f32 end, void* arg);

    /// Advances the frame by the stored frame delta using the configured play callback.
    f32 calc() {
        mFrame = mCallback(mFrame + mDelta, mStart, mEnd, mArg);
        return mFrame;
    }

    /// Advances the frame by delta using the configured play callback.
    f32 calc(f32 delta) {
        mFrame = mCallback(mFrame + delta, mStart, mEnd, mArg);
        return mFrame;
    }

    /// Evaluates the play callback at the given frame and stores the result.
    f32 setFrame(f32 frame) {
        mFrame = mCallback(frame, mStart, mEnd, mArg);
        return mFrame;
    }

    f32 mFrame;              // 0x00
    f32 mStart;              // 0x04
    f32 mEnd;                // 0x08
    f32 mDelta;              // 0x0c
    PlayCallback mCallback;  // 0x10
    void* mArg;              // 0x18
};

}  // namespace nn::g3d
