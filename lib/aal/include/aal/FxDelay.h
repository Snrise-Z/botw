#pragma once

#include <basis/seadTypes.h>
#include <cstring>
#include "aal/FxBase.h"
#include "aal/FxDelayInitializeArg.h"
#include "aal/FxDelayParamSetter.h"
#include "aal/FxInitializeArg.h"
#include "aal/FxParamSetter.h"

namespace sead {
class Heap;
namespace hostio {
class Context;
}  // namespace hostio
}  // namespace sead

namespace aal {

class SimpleTimedFader;

/// Delay effect. The (low-pass filtered) input is fed into a delay line whose feedback path scales
/// the delayed signal with mFeedback; the effect output is the delayed signal scaled with the
/// output gain, which is faded in and out by mFader.
class FxDelay : public FxBase {
public:
    SEAD_RTTI_OVERRIDE(FxDelay, FxBase)

    FxDelay();
    virtual ~FxDelay();

    virtual void initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                            sead::Heap* heap) override;
    virtual void updateParam(const FxParamSetter& setter) override;

    void calcImpl_() override;
    bool execOnBusConnectImpl_() override;
    void execOnBusDisconnectImpl_() override;
    void updateBusDataImpl_(s32 channel, void** buffers, s32 size, SampleFormat format, f32 gain,
                            DeviceType device) override;
    void genMessageImpl_(sead::hostio::Context* context) override;

private:
    /// One frame of a delay line: the two channels of a stereo pair are processed together.
    struct StereoSample {
        f32 mLeft;   // 0x00
        f32 mRight;  // 0x04
    };

    void clearBuffer_() {
        if (!mDelayBuffers || !mFilterStates)
            return;

        for (s32 i = 0; i < 3; ++i) {
            memset(mDelayBuffers[i], 0, mDelaySamples * sizeof(StereoSample));
            mFilterStates[i] = StereoSample{0.0f, 0.0f};
        }

        mDelayIndex = 0;
    }

    void updateFx4ch_(s32* left0, s32* right0, s32* left1, s32* right1, u32 count);
    void updateFx6ch_(s32* left0, s32* right0, s32* left1, s32* right1, s32* left2, s32* right2,
                      u32 count);

    bool mInitialized;             // 0x81
    StereoSample** mDelayBuffers;  // 0x88
    u32 mDelaySamples;             // 0x90
    u32 mMaxDelaySamples;          // 0x94
    u32 mDelayIndex;               // 0x98
    f32 mFeedback[2];              // 0x9c
    StereoSample* mFilterStates;   // 0xa8
    f32 mLpfCoeffA[2];             // 0xb0
    f32 mLpfCoeffB[2];             // 0xb8
    f32 mCurrentOutGain[2];        // 0xc0
    SimpleTimedFader* mFader;      // 0xc8
    /// Copy of the initialization argument and of the parameter setter's state.
    FxDelayInitializeArg mInitializeArg;  // 0xd0
    FxDelayParamSetter mParamSetter;      // 0xe0
};
static_assert(sizeof(FxDelay) == 0x100, "aal::FxDelay size mismatch");

}  // namespace aal
