#include "aal/FxReverbI3DL2.h"

#include <cstring>
#include <utility>

#include <math/seadMathCalcCommon.h>

#include "Game/seadXmlDocument.h"
#include "Game/seadXmlElement.h"
#include "KingSystem/Utils/Types.h"
#include "aal/AuxBusMgr.h"
#include "aal/Decibel.h"
#include "aal/FxReverbI3DL2ExpParamSetter.h"
#include "aal/FxReverbI3DL2InitializeArg.h"
#include "aal/SimpleTimedFader.h"
#include "aal/XmlUtil.h"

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

FxReverbI3DL2InitializeArg::FxReverbI3DL2InitializeArg() {
    mMaxDelay = 0.1f;
    mMaxReverbDelay = 0.1f;
    mMinDiffusionPercent = 50.0f;
    mMaxEarlyReflectionDelay = 0.3f;
    mPresetIndex = 3;
}

FxReverbI3DL2ExpParamSetter::FxReverbI3DL2ExpParamSetter() {
    reset();
}

void FxReverbI3DL2ExpParamSetter::resetImpl_() {
    mRoom = -1000;
    mRoomHf = 0;
    mDecayTime = 1.0f;
    mDecayHfRatio = 0.5f;
    mReflections = -1000;
    mReflectionsDelay = 0.02f;
    mReverb = -1000;
    mReverbDelay = 0.04f;
    mDiffusion = 100.0f;
    mDensity = 100.0f;
    mHfReference = 5000.0f;
    mRoomFadeTime = 0.0f;
    mEarlyReflectionDelay = 0.03f;
    mEarlyReflectionFeedback = 0.0f;
}

void FxReverbI3DL2ExpParamSetter::setRoom(s32 room, f32 fade_time) {
    mRoom = room;
    mRoomFadeTime = fade_time;
    setModifiedFlagBit_(Room);
}

void FxReverbI3DL2ExpParamSetter::setRoomHf(s32 value) {
    mRoomHf = value;
    setModifiedFlagBit_(RoomHf);
}

void FxReverbI3DL2ExpParamSetter::setDecayTime(f32 value) {
    mDecayTime = value;
    setModifiedFlagBit_(DecayTime);
}

void FxReverbI3DL2ExpParamSetter::setReverb(s32 value) {
    mReverb = value;
    setModifiedFlagBit_(Reverb);
}

void FxReverbI3DL2ExpParamSetter::setEarlyReflectionFeedback(f32 value) {
    mEarlyReflectionFeedback = value;
    setModifiedFlagBit_(EarlyReflectionFeedback);
}

// NON_MATCHING: The compiler stores the two pointers in the temporary SafeString keys separately
// instead of pairing the stores and sharing the first pointer between successive keys.
void FxReverbI3DL2ExpParamSetter::setupByXmlDocument(sead::XmlDocument* doc) {
    sead::XmlElement* root = doc->getRootElement();
    if (!root || root->getName() != "FxReverbI3DL2ExpParam")
        return;

    if (s32 value; XmlUtil::tryGetS32(&value, root, "Room"))
        setRoom(value, 0.0f);
    if (s32 value; XmlUtil::tryGetS32(&value, root, "RoomHf"))
        setRoomHf(value);
    if (f32 value; XmlUtil::tryGetF32(&value, root, "DecayTime"))
        setDecayTime(value);
    if (f32 value; XmlUtil::tryGetF32(&value, root, "DecayHfRatio")) {
        mDecayHfRatio = value;
        setModifiedFlagBit_(DecayHfRatio);
    }
    if (s32 value; XmlUtil::tryGetS32(&value, root, "Reflections")) {
        mReflections = value;
        setModifiedFlagBit_(Reflections);
    }
    if (f32 value; XmlUtil::tryGetF32(&value, root, "ReflectionsDelay")) {
        mReflectionsDelay = value;
        setModifiedFlagBit_(ReflectionsDelay);
    }
    if (s32 value; XmlUtil::tryGetS32(&value, root, "Reverb"))
        setReverb(value);
    if (f32 value; XmlUtil::tryGetF32(&value, root, "ReverbDelay")) {
        mReverbDelay = value;
        setModifiedFlagBit_(ReverbDelay);
    }
    if (f32 value; XmlUtil::tryGetF32(&value, root, "Diffusion")) {
        mDiffusion = value;
        setModifiedFlagBit_(Diffusion);
    }
    if (f32 value; XmlUtil::tryGetF32(&value, root, "Density")) {
        mDensity = value;
        setModifiedFlagBit_(Density);
    }
    if (f32 value; XmlUtil::tryGetF32(&value, root, "HfReference")) {
        mHfReference = value;
        setModifiedFlagBit_(HfReference);
    }
    if (f32 value; XmlUtil::tryGetF32(&value, root, "EarlyReflectionDelay")) {
        mEarlyReflectionDelay = value;
        setModifiedFlagBit_(EarlyReflectionDelay);
    }
    if (f32 value; XmlUtil::tryGetF32(&value, root, "EarlyReflectionFeedback"))
        setEarlyReflectionFeedback(value);
}

void FxReverbI3DL2ExpParamSetter::save() {}

void FxReverbI3DL2ExpParamSetter::load() {}

FxReverbI3DL2::FxReverbI3DL2()
    : mInitialized(false), mReflectionsDelay(nullptr), mReflectionsDelayLength(0),
      mReflectionsDelayIndex(0), mReflectionsDelayCapacity(0), mEarlyReflections(nullptr),
      mEarlyReflectionsLength(0), mEarlyReflectionsIndex(0), mEarlyReflectionFeedback(),
      mEarlyReflectionsCapacity(0), mReverbDelay(nullptr), mReverbDelayLength(0),
      mReverbDelayIndex(0), mReverbDelayCapacity(0), mDecayDelays(nullptr),
      mDecayDelayLengths(nullptr), mDecayDelayIndices(nullptr), mDecayDelayGains(nullptr),
      mDecayDelayCapacities(nullptr), mDecayFilterStates(nullptr), mDecayFilterCoeffA(),
      mDecayFilterCoeffB(), mAllpassDelays(nullptr), mAllpassLengths(nullptr),
      mAllpassIndices(nullptr), mDiffusionCoeff(), mOutputState(nullptr), mOutputFilterCoeffA(),
      mOutputFilterCoeffB(), mReflectionsGain(0.0f), mReverbGain(0.0f), mReflectionsVolume(),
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
    mDecayDelayGains = new (heap, 8) StereoSample[2];
    mDecayDelayCapacities = new (heap, 8) u32[2];
    mAllpassLengths = new (heap, 8) u32[2];
    mAllpassIndices = new (heap, 8) u32[2];
    mFader = new (heap) SimpleTimedFader(1.0f);

    const f32 sample_rate = AuxBusMgr::instance()->getSampleRate();

    mReflectionsDelayCapacity = static_cast<u32>(sample_rate * i3dl2_arg->mMaxDelay);
    mEarlyReflectionFeedback.mLeft = 0.0f;
    mEarlyReflectionFeedback.mRight = 0.0f;

    u32 early_samples = static_cast<u32>(sample_rate * i3dl2_arg->mMaxEarlyReflectionDelay);
    if (early_samples < 1)
        early_samples = 1;
    mEarlyReflectionsCapacity = early_samples;
    mEarlyReflectionsLength = early_samples;
    mReverbDelayCapacity = static_cast<u32>(sample_rate * i3dl2_arg->mMaxReverbDelay);

    const u32* preset =
        sample_rate == 32000.0f ? &sDelayPresets32000[0][0] : &sDelayPresetsOther[0][0];
    preset += i3dl2_arg->mPresetIndex * 4;
    mDelayPreset = preset;

    mDecayDelayCapacities[0] = static_cast<u32>(static_cast<f32>(preset[0]) *
                                                (2.0f - i3dl2_arg->mMinDiffusionPercent / 100.0f));
    mDecayDelayCapacities[1] = static_cast<u32>(static_cast<f32>(preset[1]) *
                                                (2.0f - i3dl2_arg->mMinDiffusionPercent / 100.0f));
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

namespace {

f32 calcFilterCoefficient(f32 gain, f32 hf_reference) {
    if (gain == 1.0f)
        return 0.0f;

    const f32 sample_rate = AuxBusMgr::instance()->getSampleRate();
    const f32 cos_w = sead::Mathf::cos(hf_reference * (2.0f * sead::Mathf::pi()) / sample_rate);
    const f32 num = 1.0f - gain * cos_w;
    const f32 sq = 2.0f * gain * (1.0f - cos_w) - gain * gain * (1.0f - cos_w * cos_w);
    return (num - sead::Mathf::sqrt(sq)) / (1.0f - gain);
}

}  // namespace

inline void FxReverbI3DL2::setRoomHf_(s32 room_hf) {
    const f32 reference = mHfReference;
    f32 coeff = 0.0f;
    if (room_hf != 0) {
        const f32 gain = sead::Mathf::expTable(static_cast<f32>(room_hf) * 0.001f *
                                               sead::Mathf::logTable(10.0f));
        coeff = calcFilterCoefficient(gain, reference);
    }
    mOutputFilterCoeffA = {1.0f - coeff, 1.0f - coeff};
    mOutputFilterCoeffB = {coeff, coeff};
    mRoomHf = room_hf;
}

inline void FxReverbI3DL2::setDecayTime_(f32 time) {
    const f32 samples = time * AuxBusMgr::instance()->getSampleRate();
    for (s32 i = 0; i < 2; ++i) {
        const f32 length = static_cast<f32>(mDecayDelayLengths[i]);
        const f32 gain = sead::Mathf::pow(10.0f, -3.0f * length / samples);
        mDecayDelayGains[i] = {gain, gain};
    }
    mDecayTime = time;
}

inline void FxReverbI3DL2::setDecayHfRatio_(f32 ratio) {
    const f32 coeff = calcFilterCoefficient(ratio * 0.9f + 0.1f, mHfReference);
    mDecayFilterCoeffA = {1.0f - coeff, 1.0f - coeff};
    mDecayFilterCoeffB = {coeff, coeff};
    mDecayHfRatio = ratio;
}

inline void FxReverbI3DL2::setReflections_(s32 reflections) {
    mReflectionsGain = Decibel::toVolumeTable(static_cast<f32>(reflections));
    const f32 volume = mReflectionsGain * mFader->getValue();
    mReflectionsVolume = {volume, volume};
}

inline void FxReverbI3DL2::setReverb_(s32 reverb) {
    mReverbGain = Decibel::toVolumeTable(static_cast<f32>(reverb));
    const f32 volume = mReverbGain * mFader->getValue();
    mReverbVolume = {volume, volume};
}

inline void FxReverbI3DL2::setDensity_(f32 density) {
    const f32 diffusion = 1.0f - density / 100.0f;
    mDiffusionCoeff = {diffusion, diffusion};
}

void FxReverbI3DL2::setupGains_(const FxReverbI3DL2ExpParamSetter& setter) {
    const f32 room = Decibel::toVolumeTable(static_cast<f32>(setter.mRoom));
    mFader->moveTo(room, 0.0f);
    setReflections_(setter.mReflections);
    const f32 feedback = setter.mEarlyReflectionFeedback;
    mEarlyReflectionFeedback = {feedback, feedback};
    mHfReference = setter.mHfReference;
    setDecayTime_(setter.mDecayTime);
    setDecayHfRatio_(setter.mDecayHfRatio);
    setDensity_(setter.mDensity);
    setRoomHf_(setter.mRoomHf);
    setReverb_(setter.mReverb);
}

// NON_MATCHING: The compiler pairs the decay gain stores after a diffusion change and reloads
// the HF reference later when laying out the unity-gain branch of the filter update.
void FxReverbI3DL2::updateParam(const FxParamSetter& setter) {
    using Params = FxReverbI3DL2ExpParamSetter;
    const auto* params = sead::DynamicCast<const Params>(&setter);
    if (params->isOnModifiedFlagBit(Params::Room)) {
        const f32 fade_time = params->mRoomFadeTime;
        const f32 room = Decibel::toVolumeTable(static_cast<f32>(params->mRoom));
        mFader->moveTo(room, fade_time);
    }
    if (params->isOnModifiedFlagBit(Params::RoomHf))
        setRoomHf_(params->mRoomHf);
    if (params->isOnModifiedFlagBit(Params::DecayTime))
        setDecayTime_(params->mDecayTime);
    if (params->isOnModifiedFlagBit(Params::DecayHfRatio))
        setDecayHfRatio_(params->mDecayHfRatio);
    if (params->isOnModifiedFlagBit(Params::Reflections))
        setReflections_(params->mReflections);

    bool clear = false;
    if (params->isOnModifiedFlagBit(Params::ReflectionsDelay)) {
        const u32 samples =
            static_cast<u32>(params->mReflectionsDelay * AuxBusMgr::instance()->getSampleRate());
        mReflectionsDelayLength =
            samples > mReflectionsDelayCapacity ? mReflectionsDelayCapacity : samples;
        clear = true;
    }
    if (params->isOnModifiedFlagBit(Params::EarlyReflectionDelay)) {
        const u32 samples = static_cast<u32>(params->mEarlyReflectionDelay *
                                             AuxBusMgr::instance()->getSampleRate());
        mEarlyReflectionsLength =
            samples > mEarlyReflectionsCapacity ? mEarlyReflectionsCapacity : samples;
        clear = true;
    }
    if (params->isOnModifiedFlagBit(Params::EarlyReflectionFeedback)) {
        const f32 feedback = params->mEarlyReflectionFeedback;
        mEarlyReflectionFeedback = {feedback, feedback};
    }
    if (params->isOnModifiedFlagBit(Params::Reverb))
        setReverb_(params->mReverb);
    if (params->isOnModifiedFlagBit(Params::ReverbDelay)) {
        const u32 samples =
            static_cast<u32>(params->mReverbDelay * AuxBusMgr::instance()->getSampleRate());
        mReverbDelayLength = samples > mReverbDelayCapacity ? mReverbDelayCapacity : samples;
        clear = true;
    }
    if (params->isOnModifiedFlagBit(Params::Diffusion)) {
        const f32 scale = 2.0f - params->mDiffusion / 100.0f;
        for (s32 i = 0; i < 2; ++i) {
            mDecayDelayLengths[i] = static_cast<u32>(scale * static_cast<f32>(mDelayPreset[i]));
            if (mDecayDelayLengths[i] > mDecayDelayCapacities[i])
                mDecayDelayLengths[i] = mDecayDelayCapacities[i];
        }
        setDecayTime_(mDecayTime);
        clear = true;
    }
    if (params->isOnModifiedFlagBit(Params::Density))
        setDensity_(params->mDensity);
    if (params->isOnModifiedFlagBit(Params::HfReference)) {
        mHfReference = params->mHfReference;
        setDecayHfRatio_(mDecayHfRatio);
        setRoomHf_(mRoomHf);
    }
    if (clear)
        clearBuffer_();
}

void FxReverbI3DL2::calcImpl_() {
    if (!mInitialized)
        return;

    mFader->calc();
    const f32 volume = mFader->getValue();
    const f32 reflections = volume * mReflectionsGain;
    const f32 reverb = volume * mReverbGain;
    mReflectionsVolume = {reflections, reflections};
    mReverbVolume = {reverb, reverb};
}

bool FxReverbI3DL2::execOnBusConnectImpl_() {
    if (!mInitialized)
        return false;
    clearBuffer_();
    return true;
}

void FxReverbI3DL2::execOnBusDisconnectImpl_() {}

void FxReverbI3DL2::updateBusDataImpl_(s32 channel, void** buffers, s32 size, SampleFormat format,
                                       f32 gain, DeviceType device) {
    if (!mInitialized)
        return;

    // AuxBusRootFx configures the effect for six channels and may pass fewer to the chain.
    s32* samples[6];
    for (s32 i = 0; i < channel; ++i)
        samples[i] = static_cast<s32*>(buffers[i]);

    switch (channel) {
    case 2:
        updateFx2ch_(samples[0], samples[1], size);
        break;
    case 4:
        updateFx4ch_(samples[0], samples[1], samples[2], samples[3], size);
        break;
    case 6:
        updateFx6ch_(samples[0], samples[1], samples[2], samples[3], samples[4], samples[5], size);
        break;
    }
}

inline void FxReverbI3DL2::advanceDelayIndices_() {
    if (mReflectionsDelayLength && ++mReflectionsDelayIndex >= mReflectionsDelayLength)
        mReflectionsDelayIndex = 0;
    if (++mEarlyReflectionsIndex >= mEarlyReflectionsLength)
        mEarlyReflectionsIndex = 0;
    if (mReverbDelayLength && ++mReverbDelayIndex >= mReverbDelayLength)
        mReverbDelayIndex = 0;
    for (s32 i = 0; i < 2; ++i) {
        if (++mDecayDelayIndices[i] >= mDecayDelayLengths[i])
            mDecayDelayIndices[i] = 0;
    }
    for (s32 i = 0; i < 2; ++i) {
        if (++mAllpassIndices[i] >= mAllpassLengths[i])
            mAllpassIndices[i] = 0;
    }
}

template <u32 NumChannels>
KSYS_ALWAYS_INLINE void FxReverbI3DL2::processSamples_(s32* (&channels)[NumChannels], u32 count) {
    // Six-channel output uses the same two stereo pairs as four-channel output.
    constexpr u32 num_pairs = NumChannels == 6 ? 2 : NumChannels / 2;
    const StereoSample feedback = mEarlyReflectionFeedback;
    const StereoSample reflections = mReflectionsVolume;
    const StereoSample decay_a = mDecayFilterCoeffA;
    const StereoSample decay_b = mDecayFilterCoeffB;
    const StereoSample diffusion = mDiffusionCoeff;
    const StereoSample output_a = mOutputFilterCoeffA;
    const StereoSample output_b = mOutputFilterCoeffB;
    const StereoSample reverb = mReverbVolume;
    const StereoSample gains[] = {mDecayDelayGains[0], mDecayDelayGains[1]};

    for (u32 frame = 0; frame < count; ++frame) {
        StereoSample input[num_pairs];
        for (u32 pair = 0; pair < num_pairs; ++pair) {
            input[pair].mLeft = static_cast<f32>(*channels[2 * pair]);
            input[pair].mRight = static_cast<f32>(*channels[2 * pair + 1]);
        }

        if (mReflectionsDelayLength) {
            for (u32 pair = 0; pair < num_pairs; ++pair)
                std::swap(input[pair], mReflectionsDelay[pair][mReflectionsDelayIndex]);
        }

        // The late path takes the same signal as the early reflections, before feedback.
        StereoSample early[num_pairs];
        for (u32 pair = 0; pair < num_pairs; ++pair) {
            StereoSample& delay = mEarlyReflections[pair][mEarlyReflectionsIndex];
            delay.mLeft = input[pair].mLeft + feedback.mLeft * delay.mLeft;
            delay.mRight = input[pair].mRight + feedback.mRight * delay.mRight;
            early[pair].mLeft = reflections.mLeft * delay.mLeft;
            early[pair].mRight = reflections.mRight * delay.mRight;
        }
        if (mReverbDelayLength) {
            for (u32 pair = 0; pair < num_pairs; ++pair)
                std::swap(input[pair], mReverbDelay[pair][mReverbDelayIndex]);
        }

        // The two decay lines run in parallel, with a low-pass filter in each feedback path.
        StereoSample taps[2][num_pairs];
        for (s32 line = 0; line < 2; ++line) {
            for (u32 pair = 0; pair < num_pairs; ++pair) {
                StereoSample& delay = mDecayDelays[line][pair][mDecayDelayIndices[line]];
                StereoSample& state = mDecayFilterStates[line][pair];
                taps[line][pair] = delay;
                const StereoSample filtered{
                    decay_a.mLeft * delay.mLeft + decay_b.mLeft * state.mLeft,
                    decay_a.mRight * delay.mRight + decay_b.mRight * state.mRight,
                };
                state = filtered;
                delay.mLeft = input[pair].mLeft + filtered.mLeft * gains[line].mLeft;
                delay.mRight = input[pair].mRight + filtered.mRight * gains[line].mRight;
            }
        }

        // Diffuse the sum through two all-pass filters in series. Keep the negated output
        // of each stage so it can be subtracted at the next stage and at the final mix.
        StereoSample late[num_pairs];
        for (u32 pair = 0; pair < num_pairs; ++pair) {
            late[pair].mLeft = -(taps[0][pair].mLeft + taps[1][pair].mLeft);
            late[pair].mRight = -(taps[0][pair].mRight + taps[1][pair].mRight);
        }
        for (s32 stage = 0; stage < 2; ++stage) {
            for (u32 pair = 0; pair < num_pairs; ++pair) {
                StereoSample& delay = mAllpassDelays[stage][pair][mAllpassIndices[stage]];
                const StereoSample previous = delay;
                delay.mLeft = diffusion.mLeft * previous.mLeft - late[pair].mLeft;
                delay.mRight = diffusion.mRight * previous.mRight - late[pair].mRight;
                late[pair].mLeft = diffusion.mLeft * delay.mLeft - previous.mLeft;
                late[pair].mRight = diffusion.mRight * delay.mRight - previous.mRight;
            }
        }

        StereoSample output[num_pairs];
        for (u32 pair = 0; pair < num_pairs; ++pair) {
            StereoSample& state = mOutputState[pair];
            const f32 left = early[pair].mLeft - reverb.mLeft * late[pair].mLeft;
            const f32 right = early[pair].mRight - reverb.mRight * late[pair].mRight;
            output[pair].mLeft = output_b.mLeft * state.mLeft + output_a.mLeft * left;
            output[pair].mRight = output_b.mRight * state.mRight + output_a.mRight * right;
            state.mLeft = output[pair].mLeft;
            state.mRight = output[pair].mRight;
        }
        for (u32 pair = 0; pair < num_pairs; ++pair) {
            *channels[2 * pair]++ = static_cast<s32>(output[pair].mLeft);
            *channels[2 * pair + 1]++ = static_cast<s32>(output[pair].mRight);
        }
        if constexpr (NumChannels == 6) {
            *channels[4]++ = 0;
            *channels[5]++ = 0;
        }
        advanceDelayIndices_();
    }
}

// NON_MATCHING: The compiler keeps both decay gains in registers after the count check instead
// of copying them to the stack first and pairs the two channels' pre-delay accesses.
void FxReverbI3DL2::updateFx2ch_(s32* left, s32* right, u32 count) {
    s32* channels[] = {left, right};
    processSamples_(channels, count);
}

// NON_MATCHING: The compiler loads the decay gains directly after the count check instead of
// using a stack copy and interleaves the two stereo pairs' filter arithmetic differently.
void FxReverbI3DL2::updateFx4ch_(s32* left0, s32* right0, s32* left1, s32* right1, u32 count) {
    s32* channels[] = {left0, right0, left1, right1};
    processSamples_(channels, count);
}

// NON_MATCHING: As in the four-channel path, the compiler keeps the decay gains in registers
// and interleaves the two stereo pairs differently; the two extra channels are cleared in place.
void FxReverbI3DL2::updateFx6ch_(s32* left0, s32* right0, s32* left1, s32* right1, s32* left2,
                                 s32* right2, u32 count) {
    s32* channels[] = {left0, right0, left1, right1, left2, right2};
    processSamples_(channels, count);
}

void FxReverbI3DL2::genMessageImpl_(sead::hostio::Context*) {}

}  // namespace aal
