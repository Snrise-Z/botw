#pragma once

#include <basis/seadTypes.h>
#include "aal/FxBase.h"
#include "aal/FxInitializeArg.h"
#include "aal/FxParamSetter.h"
#include "aal/FxReverbI3DL2ExpParamSetter.h"

namespace sead {
class Heap;
namespace hostio {
class Context;
}  // namespace hostio
}  // namespace sead

namespace aal {

class SimpleTimedFader;

/// I3DL2 reverb effect. The delay taps and filter coefficients are derived from the parameters of
/// the (extended) initialize argument and parameter setter.
class FxReverbI3DL2 : public FxBase {
public:
    FxReverbI3DL2();
    virtual ~FxReverbI3DL2();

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
    /// One frame of a delay line: the two channels of the effect are processed together.
    struct StereoSample {
        f32 mLeft;   // 0x00
        f32 mRight;  // 0x04
    };

    void allocBuffer_(sead::Heap* heap);
    void clearBuffer_();
    void setupGains_(const FxReverbI3DL2ExpParamSetter& setter);

    bool mInitialized;                  // 0x81
    StereoSample** mReflectionsDelay;   // 0x88
    u32 mReflectionsDelayLength;        // 0x90
    u32 mReflectionsDelayIndex;         // 0x94
    u32 mReflectionsDelayCapacity;      // 0x98
    StereoSample** mEarlyReflections;   // 0xa0
    u32 mEarlyReflectionsLength;        // 0xa8
    u32 mEarlyReflectionsIndex;         // 0xac
    f32 mEarlyReflectionFeedbackL;      // 0xb0
    f32 mEarlyReflectionFeedbackR;      // 0xb4
    u32 mEarlyReflectionsCapacity;      // 0xb8
    StereoSample** mReverbDelay;        // 0xc0
    u32 mReverbDelayLength;             // 0xc8
    u32 mReverbDelayIndex;              // 0xcc
    u32 mReverbDelayCapacity;           // 0xd0
    StereoSample*** mDecayDelays;       // 0xd8
    u32* mDecayDelayLengths;            // 0xe0
    u32* mDecayDelayIndices;            // 0xe8
    f32* mDecayDelayGains;              // 0xf0
    u32* mDecayDelayCapacities;         // 0xf8
    StereoSample** mDecayFilterStates;  // 0x100
    f32 mDecayFilterCoeffA[2];          // 0x108
    f32 mDecayFilterCoeffB[2];          // 0x110
    StereoSample*** mAllpassDelays;     // 0x118
    u32* mAllpassLengths;               // 0x120
    u32* mAllpassIndices;               // 0x128
    f32 mDiffusionCoeff[2];             // 0x130
    StereoSample* mOutputState;         // 0x138
    f32 mAllpassCoeffC[2];              // 0x140
    f32 mAllpassCoeffD[2];              // 0x148
    f32 mReflectionsGain;               // 0x150
    f32 mReverbGain;                    // 0x154
    f32 mReflectionsVolume[2];          // 0x158
    f32 mReverbVolume[2];               // 0x160
    f32 mHfReference;                   // 0x168
    f32 mDecayTime;                     // 0x16c
    f32 mDecayHfRatio;                  // 0x170
    s32 mRoomHf;                        // 0x174
    const u32* mDelayPreset;            // 0x178
    SimpleTimedFader* mFader;           // 0x180
};
static_assert(sizeof(FxReverbI3DL2) == 0x188, "aal::FxReverbI3DL2 size mismatch");

}  // namespace aal
