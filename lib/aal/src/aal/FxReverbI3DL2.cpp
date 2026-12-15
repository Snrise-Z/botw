#include "aal/FxReverbI3DL2.h"

#include <cstring>

#include <math/seadMathCalcCommon.h>

#include "aal/AuxBusMgr.h"
#include "aal/Decibel.h"
#include "aal/FxReverbI3DL2ExpParamSetter.h"
#include "aal/FxReverbI3DL2InitializeArg.h"
#include "aal/SimpleTimedFader.h"

namespace aal {

namespace {

/// Delay taps (in samples) for the early reflection and late reverb sections at 32 kHz and at the
/// other supported sample rates. The last row is unused padding.
const u32 sDelayPresets32000[6][4] = {
    {149, 293, 251, 103},   {947, 1361, 433, 137},  {1279, 1531, 509, 149},
    {1531, 1847, 563, 179}, {1823, 2357, 571, 137}, {0, 0, 0, 0},
};

const u32 sDelayPresetsOther[6][4] = {
    {223, 439, 379, 157},   {1423, 2039, 647, 211}, {1913, 2297, 761, 223},
    {2297, 2777, 839, 269}, {2731, 3539, 857, 211}, {0, 0, 0, 0},
};

}  // namespace

FxReverbI3DL2::FxReverbI3DL2()
    : mInitialized(false), mReflectionsDelay(nullptr), mReflectionsDelayLength(0),
      mReflectionsDelayIndex(0), mReflectionsDelayCapacity(0), mEarlyReflections(nullptr),
      mEarlyReflectionsLength(0), mEarlyReflectionsIndex(0), mEarlyReflectionFeedbackL(0.0f),
      mEarlyReflectionFeedbackR(0.0f), mEarlyReflectionsCapacity(0), mReverbDelay(nullptr),
      mReverbDelayLength(0), mReverbDelayIndex(0), mReverbDelayCapacity(0), mDecayDelays(nullptr),
      mDecayDelayLengths(nullptr), mDecayDelayIndices(nullptr), mDecayDelayGains(nullptr),
      mDecayDelayCapacities(nullptr), mDecayFilterStates(nullptr), mDecayFilterCoeffA(),
      mDecayFilterCoeffB(), mAllpassDelays(nullptr), mAllpassLengths(nullptr),
      mAllpassIndices(nullptr), mDiffusionCoeff(), mOutputState(nullptr), mAllpassCoeffC(),
      mAllpassCoeffD(), mReflectionsGain(0.0f), mReverbGain(0.0f), mReflectionsVolume(),
      mReverbVolume(), mHfReference(0.0f), mDecayTime(0.0f), mDecayHfRatio(0.0f), mRoomHf(0),
      mDelayPreset(nullptr), mFader(nullptr) {}

// NON_MATCHING: the compiler issues the load of the following member pointer before the nulling
// store of the previous one while freeing the leaf buffers; the pointers freed and cleared are the
// same.
FxReverbI3DL2::~FxReverbI3DL2() {
    if (mReflectionsDelay) {
        delete[] mReflectionsDelay[0];
        delete[] mReflectionsDelay[1];
        delete[] mReflectionsDelay[2];
        delete[] mReflectionsDelay;
        mReflectionsDelay = nullptr;
    }
    if (mEarlyReflections) {
        delete[] mEarlyReflections[0];
        delete[] mEarlyReflections[1];
        delete[] mEarlyReflections[2];
        delete[] mEarlyReflections;
        mEarlyReflections = nullptr;
    }
    if (mReverbDelay) {
        delete[] mReverbDelay[0];
        delete[] mReverbDelay[1];
        delete[] mReverbDelay[2];
        delete[] mReverbDelay;
        mReverbDelay = nullptr;
    }
    if (mDecayDelays) {
        delete[] mDecayDelays[0][0];
        delete[] mDecayDelays[0][1];
        delete[] mDecayDelays[0][2];
        delete[] mDecayDelays[0];
        delete[] mDecayFilterStates[0];
        delete[] mDecayDelays[1][0];
        delete[] mDecayDelays[1][1];
        delete[] mDecayDelays[1][2];
        delete[] mDecayDelays[1];
        delete[] mDecayFilterStates[1];
        delete[] mDecayDelays;
        mDecayDelays = nullptr;
        delete[] mDecayFilterStates;
        mDecayFilterStates = nullptr;
    }
    delete[] mDecayDelayLengths;
    mDecayDelayLengths = nullptr;
    delete[] mDecayDelayIndices;
    mDecayDelayIndices = nullptr;
    delete[] mDecayDelayGains;
    mDecayDelayGains = nullptr;
    delete[] mDecayDelayCapacities;
    mDecayDelayCapacities = nullptr;
    if (mAllpassDelays) {
        delete[] mAllpassDelays[0][0];
        delete[] mAllpassDelays[0][1];
        delete[] mAllpassDelays[0][2];
        delete[] mAllpassDelays[0];
        delete[] mAllpassDelays[1][0];
        delete[] mAllpassDelays[1][1];
        delete[] mAllpassDelays[1][2];
        delete[] mAllpassDelays[1];
        delete[] mAllpassDelays;
        mAllpassDelays = nullptr;
    }
    delete[] mAllpassLengths;
    mAllpassLengths = nullptr;
    delete[] mAllpassIndices;
    mAllpassIndices = nullptr;
    delete[] mOutputState;
    mOutputState = nullptr;
    if (mFader) {
        delete mFader;
        mFader = nullptr;
    }
}

// NON_MATCHING: temporaries are allocated to different registers, the sample-count clamp uses an
// equality test instead of a greater-than test, and the delay preset tables are emitted at a
// different address; the values computed and stored are identical.
void FxReverbI3DL2::initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                               sead::Heap* heap) {
    if (mInitialized)
        return;

    const FxReverbI3DL2InitializeArg* i3dl2_arg =
        sead::DynamicCast<const FxReverbI3DL2InitializeArg>(&arg);
    const FxReverbI3DL2ExpParamSetter* i3dl2_setter =
        sead::DynamicCast<const FxReverbI3DL2ExpParamSetter>(&setter);

    mDecayDelayLengths = new (heap, 8) u32[2];
    mDecayDelayIndices = new (heap, 8) u32[2];
    mDecayDelayGains = new (heap, 8) f32[4];
    mDecayDelayCapacities = new (heap, 8) u32[2];
    mAllpassLengths = new (heap, 8) u32[2];
    mAllpassIndices = new (heap, 8) u32[2];
    mFader = new (heap) SimpleTimedFader(1.0f);

    const f32 sample_rate = AuxBusMgr::instance()->getSampleRate();

    mReflectionsDelayCapacity = static_cast<u32>(sample_rate * i3dl2_arg->mValue);
    mEarlyReflectionFeedbackL = 0.0f;
    mEarlyReflectionFeedbackR = 0.0f;

    u32 decay_time_samples = static_cast<u32>(sample_rate * i3dl2_arg->mDecayTime);
    if (decay_time_samples < 1)
        decay_time_samples = 1;
    mEarlyReflectionsCapacity = decay_time_samples;
    mEarlyReflectionsLength = decay_time_samples;
    mReverbDelayCapacity = static_cast<u32>(sample_rate * i3dl2_arg->mReflectionsDelay);

    const u32* preset =
        sample_rate == 32000.0f ? &sDelayPresets32000[0][0] : &sDelayPresetsOther[0][0];
    preset += i3dl2_arg->mPresetIndex * 4;
    mDelayPreset = preset;

    mDecayDelayCapacities[0] = static_cast<u32>(static_cast<f32>(preset[0]) *
                                                (2.0f - i3dl2_arg->mDiffusionPercent / 100.0f));
    mDecayDelayCapacities[1] = static_cast<u32>(static_cast<f32>(preset[1]) *
                                                (2.0f - i3dl2_arg->mDiffusionPercent / 100.0f));
    mAllpassLengths[0] = preset[2];
    mAllpassLengths[1] = preset[3];

    u32 samples = static_cast<u32>(sample_rate * i3dl2_setter->mReflectionsDelay);
    mReflectionsDelayLength =
        samples > mReflectionsDelayCapacity ? mReflectionsDelayCapacity : samples;
    samples = static_cast<u32>(sample_rate * i3dl2_setter->mEarlyReflectionDelay);
    mEarlyReflectionsLength =
        samples > mEarlyReflectionsCapacity ? mEarlyReflectionsCapacity : samples;
    samples = static_cast<u32>(sample_rate * i3dl2_setter->mReverbDelay);
    mReverbDelayLength = samples > mReverbDelayCapacity ? mReverbDelayCapacity : samples;

    mDecayDelayLengths[0] =
        static_cast<u32>(static_cast<f32>(preset[0]) * (2.0f - i3dl2_setter->mDiffusion / 100.0f));
    if (mDecayDelayLengths[0] > mDecayDelayCapacities[0])
        mDecayDelayLengths[0] = mDecayDelayCapacities[0];
    mDecayDelayLengths[1] =
        static_cast<u32>(static_cast<f32>(preset[1]) * (2.0f - i3dl2_setter->mDiffusion / 100.0f));
    if (mDecayDelayLengths[1] > mDecayDelayCapacities[1])
        mDecayDelayLengths[1] = mDecayDelayCapacities[1];

    allocBuffer_(heap);
    clearBuffer_();
    setupGains_(*i3dl2_setter);
    mInitialized = true;
}

void FxReverbI3DL2::allocBuffer_(sead::Heap* heap) {
    if (mReflectionsDelayCapacity != 0) {
        mReflectionsDelay = new (heap, 8) StereoSample*[3];
        mReflectionsDelay[0] = new (heap, 0x40) StereoSample[mReflectionsDelayCapacity];
        mReflectionsDelay[1] = new (heap, 0x40) StereoSample[mReflectionsDelayCapacity];
        mReflectionsDelay[2] = new (heap, 0x40) StereoSample[mReflectionsDelayCapacity];
    }

    mEarlyReflections = new (heap, 8) StereoSample*[3];
    mEarlyReflections[0] = new (heap, 0x40) StereoSample[mEarlyReflectionsCapacity];
    mEarlyReflections[1] = new (heap, 0x40) StereoSample[mEarlyReflectionsCapacity];
    mEarlyReflections[2] = new (heap, 0x40) StereoSample[mEarlyReflectionsCapacity];

    if (mReverbDelayCapacity != 0) {
        mReverbDelay = new (heap, 8) StereoSample*[3];
        mReverbDelay[0] = new (heap, 0x40) StereoSample[mReverbDelayCapacity];
        mReverbDelay[1] = new (heap, 0x40) StereoSample[mReverbDelayCapacity];
        mReverbDelay[2] = new (heap, 0x40) StereoSample[mReverbDelayCapacity];
    }

    mDecayDelays = new (heap, 8) StereoSample**[2];
    mDecayFilterStates = new (heap, 8) StereoSample*[2];

    mDecayDelays[0] = new (heap, 8) StereoSample*[3];
    mDecayFilterStates[0] = new (heap, 8) StereoSample[3];
    mDecayDelays[0][0] = new (heap, 0x40) StereoSample[mDecayDelayCapacities[0]];
    mDecayDelays[0][1] = new (heap, 0x40) StereoSample[mDecayDelayCapacities[0]];
    mDecayDelays[0][2] = new (heap, 0x40) StereoSample[mDecayDelayCapacities[0]];

    mDecayDelays[1] = new (heap, 8) StereoSample*[3];
    mDecayFilterStates[1] = new (heap, 8) StereoSample[3];
    mDecayDelays[1][0] = new (heap, 0x40) StereoSample[mDecayDelayCapacities[1]];
    mDecayDelays[1][1] = new (heap, 0x40) StereoSample[mDecayDelayCapacities[1]];
    mDecayDelays[1][2] = new (heap, 0x40) StereoSample[mDecayDelayCapacities[1]];

    mAllpassDelays = new (heap, 8) StereoSample**[2];

    mAllpassDelays[0] = new (heap, 8) StereoSample*[3];
    mAllpassDelays[0][0] = new (heap, 0x40) StereoSample[mAllpassLengths[0]];
    mAllpassDelays[0][1] = new (heap, 0x40) StereoSample[mAllpassLengths[0]];
    mAllpassDelays[0][2] = new (heap, 0x40) StereoSample[mAllpassLengths[0]];

    mAllpassDelays[1] = new (heap, 8) StereoSample*[3];
    mAllpassDelays[1][0] = new (heap, 0x40) StereoSample[mAllpassLengths[1]];
    mAllpassDelays[1][1] = new (heap, 0x40) StereoSample[mAllpassLengths[1]];
    mAllpassDelays[1][2] = new (heap, 0x40) StereoSample[mAllpassLengths[1]];

    mOutputState = new (heap, 8) StereoSample[3];
}

void FxReverbI3DL2::clearBuffer_() {
    if (mReflectionsDelay[0])
        memset(mReflectionsDelay[0], 0, mReflectionsDelayLength * sizeof(StereoSample));
    memset(mEarlyReflections[0], 0, mEarlyReflectionsLength * sizeof(StereoSample));
    if (mReverbDelay[0])
        memset(mReverbDelay[0], 0, mReverbDelayLength * sizeof(StereoSample));
    if (mReflectionsDelay[1])
        memset(mReflectionsDelay[1], 0, mReflectionsDelayLength * sizeof(StereoSample));
    memset(mEarlyReflections[1], 0, mEarlyReflectionsLength * sizeof(StereoSample));
    if (mReverbDelay[1])
        memset(mReverbDelay[1], 0, mReverbDelayLength * sizeof(StereoSample));
    if (mReflectionsDelay[2])
        memset(mReflectionsDelay[2], 0, mReflectionsDelayLength * sizeof(StereoSample));
    memset(mEarlyReflections[2], 0, mEarlyReflectionsLength * sizeof(StereoSample));
    if (mReverbDelay[2])
        memset(mReverbDelay[2], 0, mReverbDelayLength * sizeof(StereoSample));

    for (s32 i = 0; i < 2; ++i) {
        memset(mDecayDelays[i][0], 0, mDecayDelayLengths[i] * sizeof(StereoSample));
        mDecayFilterStates[i][0] = StereoSample{0.0f, 0.0f};
        memset(mDecayDelays[i][1], 0, mDecayDelayLengths[i] * sizeof(StereoSample));
        mDecayFilterStates[i][1] = StereoSample{0.0f, 0.0f};
        memset(mDecayDelays[i][2], 0, mDecayDelayLengths[i] * sizeof(StereoSample));
        mDecayFilterStates[i][2] = StereoSample{0.0f, 0.0f};
    }

    for (s32 i = 0; i < 2; ++i) {
        memset(mAllpassDelays[i][0], 0, mAllpassLengths[i] * sizeof(StereoSample));
        memset(mAllpassDelays[i][1], 0, mAllpassLengths[i] * sizeof(StereoSample));
        memset(mAllpassDelays[i][2], 0, mAllpassLengths[i] * sizeof(StereoSample));
    }

    mOutputState[0] = StereoSample{0.0f, 0.0f};
    mOutputState[1] = StereoSample{0.0f, 0.0f};
    mOutputState[2] = StereoSample{0.0f, 0.0f};

    mReflectionsDelayIndex = 0;
    mEarlyReflectionsIndex = 0;
    mReverbDelayIndex = 0;
    mDecayDelayIndices[0] = 0;
    mDecayDelayIndices[1] = 0;
    mAllpassIndices[0] = 0;
    mAllpassIndices[1] = 0;
}

// NON_MATCHING: the compiler keeps the delay buffer pointers in callee-saved registers and pads
// the stack frame accordingly; the values computed are identical.
void FxReverbI3DL2::setupGains_(const FxReverbI3DL2ExpParamSetter& setter) {
    mFader->moveTo(Decibel::toVolumeTable(static_cast<f32>(setter.mRoom)), 0.0f);

    const f32 reflections_gain = Decibel::toVolumeTable(static_cast<f32>(setter.mReflections));
    mReflectionsGain = reflections_gain;
    const f32 fader_value = mFader->getValue();
    mReflectionsVolume[0] = reflections_gain * fader_value;
    mReflectionsVolume[1] = reflections_gain * fader_value;
    const f32 feedback = setter.mEarlyReflectionFeedback;
    mEarlyReflectionFeedbackL = feedback;
    mEarlyReflectionFeedbackR = feedback;
    mHfReference = setter.mHfReference;

    const f32 sample_rate = AuxBusMgr::instance()->getSampleRate();
    const f32 decay_time_samples = setter.mDecayTime * sample_rate;

    f32* decay_gains = mDecayDelayGains;
    const u32* decay_lengths = mDecayDelayLengths;
    const f32 decay_gain0 =
        sead::Mathf::pow(10.0f, -3.0f * static_cast<f32>(decay_lengths[0]) / decay_time_samples);
    decay_gains[0] = decay_gain0;
    decay_gains[1] = decay_gain0;
    const f32 decay_gain1 =
        sead::Mathf::pow(10.0f, -3.0f * static_cast<f32>(decay_lengths[1]) / decay_time_samples);
    decay_gains[2] = decay_gain1;
    decay_gains[3] = decay_gain1;
    mDecayTime = setter.mDecayTime;

    const f32 two_pi = 2.0f * sead::Mathf::pi();
    f32 coeff_a = 1.0f;
    f32 coeff_b = 0.0f;
    const f32 hf_term = setter.mDecayHfRatio * 0.9f + 0.1f;
    if (hf_term != 1.0f) {
        const f32 cos_w = sead::Mathf::cos(mHfReference * two_pi / sample_rate);
        const f32 num = 1.0f - hf_term * cos_w;
        const f32 sq = 2.0f * hf_term * (1.0f - cos_w) - hf_term * hf_term * (1.0f - cos_w * cos_w);
        const f32 root = sead::Mathf::sqrt(sq);
        coeff_b = (num - root) / (1.0f - hf_term);
        coeff_a = 1.0f - coeff_b;
    }
    mDecayFilterCoeffA[0] = coeff_a;
    mDecayFilterCoeffA[1] = coeff_a;
    mDecayFilterCoeffB[0] = coeff_b;
    mDecayFilterCoeffB[1] = coeff_b;

    const f32 diffusion = 1.0f + setter.mDensity / -100.0f;
    mDiffusionCoeff[0] = diffusion;
    mDiffusionCoeff[1] = diffusion;

    f32 room_hf_gain = 0.0f;
    if (setter.mRoomHf != 0) {
        const f32 gain = sead::Mathf::expTable(static_cast<f32>(setter.mRoomHf) * 0.001f *
                                               sead::Mathf::logTable(10.0f));
        if (gain != 1.0f) {
            const f32 cos_w = sead::Mathf::cos(mHfReference * two_pi / sample_rate);
            const f32 num = 1.0f - gain * cos_w;
            const f32 sq = 2.0f * gain * (1.0f - cos_w) - gain * gain * (1.0f - cos_w * cos_w);
            const f32 root = sead::Mathf::sqrt(sq);
            room_hf_gain = (num - root) / (1.0f - gain);
        }
    }
    mAllpassCoeffC[0] = 1.0f - room_hf_gain;
    mAllpassCoeffC[1] = 1.0f - room_hf_gain;
    mAllpassCoeffD[0] = room_hf_gain;
    mAllpassCoeffD[1] = room_hf_gain;
    mRoomHf = setter.mRoomHf;

    const f32 reverb_gain = Decibel::toVolumeTable(static_cast<f32>(setter.mReverb));
    mReverbGain = reverb_gain;
    mReverbVolume[0] = reverb_gain * fader_value;
    mReverbVolume[1] = reverb_gain * fader_value;
}

}  // namespace aal
