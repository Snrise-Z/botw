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
    /// Each delay line and filter processes the left and right channels of a stereo pair together.
    struct StereoSample {
        f32 mLeft;   // 0x00
        f32 mRight;  // 0x04
    };

    void allocBuffer_(sead::Heap* heap);
    void clearBuffer_();
    void setupGains_(const FxReverbI3DL2ExpParamSetter& setter);
    void setRoomHf_(s32 room_hf);
    void setDecayTime_(f32 time);
    void setDecayHfRatio_(f32 ratio);
    void setReflections_(s32 reflections);
    void setReverb_(s32 reverb);
    void setDensity_(f32 density);

    void updateFx2ch_(s32* left, s32* right, u32 count);
    void updateFx4ch_(s32* left0, s32* right0, s32* left1, s32* right1, u32 count);
    void updateFx6ch_(s32* left0, s32* right0, s32* left1, s32* right1, s32* left2, s32* right2,
                      u32 count);
    template <u32 NumChannels>
    void processSamples_(s32* (&channels)[NumChannels], u32 count);
    void advanceDelayIndices_();

    bool mInitialized;                  // 0x81
    StereoSample** mReflectionsDelay;   // 0x88
    u32 mReflectionsDelayLength;        // 0x90
    u32 mReflectionsDelayIndex;         // 0x94
    u32 mReflectionsDelayCapacity;      // 0x98
    StereoSample** mEarlyReflections;   // 0xa0
    u32 mEarlyReflectionsLength;        // 0xa8
    u32 mEarlyReflectionsIndex;         // 0xac
    StereoSample mEarlyReflectionFeedback;  // 0xb0
    u32 mEarlyReflectionsCapacity;      // 0xb8
    StereoSample** mReverbDelay;        // 0xc0
    u32 mReverbDelayLength;             // 0xc8
    u32 mReverbDelayIndex;              // 0xcc
    u32 mReverbDelayCapacity;           // 0xd0
    StereoSample*** mDecayDelays;       // 0xd8
    u32* mDecayDelayLengths;            // 0xe0
    u32* mDecayDelayIndices;            // 0xe8
    StereoSample* mDecayDelayGains;     // 0xf0
    u32* mDecayDelayCapacities;         // 0xf8
    StereoSample** mDecayFilterStates;  // 0x100
    StereoSample mDecayFilterCoeffA;    // 0x108
    StereoSample mDecayFilterCoeffB;    // 0x110
    StereoSample*** mAllpassDelays;     // 0x118
    u32* mAllpassLengths;               // 0x120
    u32* mAllpassIndices;               // 0x128
    StereoSample mDiffusionCoeff;       // 0x130
    StereoSample* mOutputState;         // 0x138
    StereoSample mOutputFilterCoeffA;   // 0x140
    StereoSample mOutputFilterCoeffB;   // 0x148
    f32 mReflectionsGain;               // 0x150
    f32 mReverbGain;                    // 0x154
    StereoSample mReflectionsVolume;    // 0x158
    StereoSample mReverbVolume;         // 0x160
    f32 mHfReference;                   // 0x168
    f32 mDecayTime;                     // 0x16c
    f32 mDecayHfRatio;                  // 0x170
    s32 mRoomHf;                        // 0x174
    const u32* mDelayPreset;            // 0x178
    SimpleTimedFader* mFader;           // 0x180
};
static_assert(sizeof(FxReverbI3DL2) == 0x188, "aal::FxReverbI3DL2 size mismatch");

}  // namespace aal
