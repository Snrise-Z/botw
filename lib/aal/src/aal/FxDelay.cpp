#include "aal/FxDelay.h"

#include <cstring>

#include <hostio/seadHostIOContext.h>
#include <math/seadMathCalcCommon.h>

#include "Game/seadXmlDocument.h"
#include "Game/seadXmlElement.h"
#include "aal/AuxBusMgr.h"
#include "aal/FxDelayInitializeArg.h"
#include "aal/FxDelayParamSetter.h"
#include "aal/SimpleTimedFader.h"
#include "aal/XmlUtil.h"

namespace aal {

namespace {

/// Lowest low-pass filter coefficient the delay input filter is allowed to use.
const f32 cMinLpfCoeff = 0.05f;

}  // namespace

// The helper classes of the delay FX are implemented in this translation unit, next to FxDelay
// itself, so that FxDelay's constructor inlines their constructors.
FxDelayInitializeArg::FxDelayInitializeArg() {
    mMaxDelay = 0.1f;
}

FxDelayParamSetter::FxDelayParamSetter()
    : mDelay(0.1f), mFeedback(0.4f), mOutGain(1.0f), mLpf(1.0f) {
    reset();
}

void FxDelayParamSetter::resetImpl_() {
    mDelay = 0.1f;
    mFeedback = 0.4f;
    mOutGain = 1.0f;
    mLpf = 1.0f;
}

void FxDelayParamSetter::setDelay(f32 value) {
    mDelay = value;
    setModifiedFlagBit_(Delay);
}

void FxDelayParamSetter::setFeedback(f32 value) {
    mFeedback = value;
    setModifiedFlagBit_(Feedback);
}

void FxDelayParamSetter::setOutGain(f32 gain, f32 fade_time) {
    mOutGain = gain;
    mFadeTime = fade_time;
    setModifiedFlagBit_(OutGain);
}

void FxDelayParamSetter::setLpf(f32 value) {
    mLpf = value;
    setModifiedFlagBit_(Lpf);
}

// NON_MATCHING: The compiler builds each temporary SafeString key with separate stores instead
// of pairing its two pointers and reusing the first pointer across keys.
void FxDelayParamSetter::setupByXmlDocument(sead::XmlDocument* doc) {
    sead::XmlElement* root = doc->getRootElement();
    if (!root || root->getName() != "FxDelayParam")
        return;

    if (f32 value; XmlUtil::tryGetF32(&value, root, "Delay"))
        setDelay(value);
    if (f32 value; XmlUtil::tryGetF32(&value, root, "Feedback"))
        setFeedback(value);
    if (f32 value; XmlUtil::tryGetF32(&value, root, "OutGain"))
        setOutGain(value, 0.0f);
    if (f32 value; XmlUtil::tryGetF32(&value, root, "Lpf"))
        setLpf(value);
}

void FxDelayParamSetter::save() {}

void FxDelayParamSetter::load() {}

FxDelay::FxDelay()
    : mInitialized(false), mDelayBuffers(nullptr), mDelaySamples(0), mMaxDelaySamples(0),
      mDelayIndex(0), mFilterStates(nullptr), mFader(nullptr), mInitializeArg(), mParamSetter() {
    mFeedback[0] = 0.0f;
    mFeedback[1] = 0.0f;
    mLpfCoeffA[0] = 0.0f;
    mLpfCoeffA[1] = 0.0f;
    mLpfCoeffB[0] = 0.0f;
    mLpfCoeffB[1] = 0.0f;
    mCurrentOutGain[0] = 0.0f;
    mCurrentOutGain[1] = 0.0f;
}

FxDelay::~FxDelay() {
    if (mDelayBuffers) {
        delete[] mDelayBuffers[0];
        delete[] mDelayBuffers[1];
        delete[] mDelayBuffers[2];
        // The pointer table is released with scalar delete, as in the original code.
        delete mDelayBuffers;
        mDelayBuffers = nullptr;
    }

    if (mFader) {
        delete mFader;
        mFader = nullptr;
    }
}

void FxDelay::initialize(const FxInitializeArg& arg, const FxParamSetter& setter,
                         sead::Heap* heap) {
    if (mInitialized)
        return;

    const FxDelayInitializeArg* delay_arg = sead::DynamicCast<const FxDelayInitializeArg>(&arg);
    const FxDelayParamSetter* delay_setter = sead::DynamicCast<const FxDelayParamSetter>(&setter);

    u32 max_delay_samples =
        static_cast<u32>(delay_arg->mMaxDelay * AuxBusMgr::instance()->getSampleRate());
    max_delay_samples = sead::Mathi::clampMin(static_cast<s32>(max_delay_samples), 1);
    mMaxDelaySamples = max_delay_samples;

    u32 delay_samples =
        static_cast<u32>(delay_setter->mDelay * AuxBusMgr::instance()->getSampleRate());
    delay_samples = sead::Mathi::clampMin(static_cast<s32>(delay_samples), 1);
    if (delay_samples > max_delay_samples)
        delay_samples = max_delay_samples;
    mDelaySamples = delay_samples;

    mDelayBuffers = new (heap, 0x20) StereoSample*[3];
    mDelayBuffers[0] = new (heap, 0x20) StereoSample[mMaxDelaySamples];
    mDelayBuffers[1] = new (heap, 0x20) StereoSample[mMaxDelaySamples];
    mDelayBuffers[2] = new (heap, 0x20) StereoSample[mMaxDelaySamples];
    mFilterStates = new (heap, 0x20) StereoSample[3];

    mFader = new (heap, 8) SimpleTimedFader(1.0f);

    const f32 feedback = delay_setter->mFeedback;
    mFeedback[0] = feedback;
    mFeedback[1] = feedback;
    mFader->moveTo(delay_setter->mOutGain, 0.0f);

    const f32 lpf = sead::Mathf::clampMin(delay_setter->mLpf, cMinLpfCoeff);
    mLpfCoeffA[0] = lpf;
    mLpfCoeffA[1] = lpf;
    mLpfCoeffB[0] = 1.0f - lpf;
    mLpfCoeffB[1] = 1.0f - lpf;

    clearBuffer_();

    mInitializeArg.mMaxDelay = delay_arg->mMaxDelay;
    mParamSetter = *delay_setter;
    mParamSetter.resetModifiedFlag();
    mInitialized = true;
}

void FxDelay::updateParam(const FxParamSetter& setter) {
    const FxDelayParamSetter* delay_setter = sead::DynamicCast<const FxDelayParamSetter>(&setter);

    if (delay_setter->isOnModifiedFlagBit(FxDelayParamSetter::Delay)) {
        u32 delay_samples =
            static_cast<u32>(delay_setter->mDelay * AuxBusMgr::instance()->getSampleRate());
        delay_samples = sead::Mathi::clampMin(static_cast<s32>(delay_samples), 1);
        if (delay_samples > mMaxDelaySamples)
            delay_samples = mMaxDelaySamples;
        mDelaySamples = delay_samples;

        clearBuffer_();

        mParamSetter.mDelay = delay_setter->mDelay;
    }

    if (delay_setter->isOnModifiedFlagBit(FxDelayParamSetter::Feedback)) {
        const f32 feedback = delay_setter->mFeedback;
        mFeedback[0] = feedback;
        mFeedback[1] = feedback;
        mParamSetter.mFeedback = delay_setter->mFeedback;
    }

    if (delay_setter->isOnModifiedFlagBit(FxDelayParamSetter::OutGain)) {
        mFader->moveTo(delay_setter->mOutGain, delay_setter->mFadeTime);
        mParamSetter.mOutGain = delay_setter->mOutGain;
    }

    if (delay_setter->isOnModifiedFlagBit(FxDelayParamSetter::Lpf)) {
        const f32 lpf = sead::Mathf::clampMin(delay_setter->mLpf, cMinLpfCoeff);
        mLpfCoeffA[0] = lpf;
        mLpfCoeffA[1] = lpf;
        mLpfCoeffB[0] = 1.0f - lpf;
        mLpfCoeffB[1] = 1.0f - lpf;
        mParamSetter.mLpf = delay_setter->mLpf;
    }

    mParamSetter.resetModifiedFlag();
}

void FxDelay::calcImpl_() {
    if (!mInitialized)
        return;

    mFader->calc();
    const f32 out_gain = mFader->getValue();
    mCurrentOutGain[0] = out_gain;
    mCurrentOutGain[1] = out_gain;
}

bool FxDelay::execOnBusConnectImpl_() {
    if (!mInitialized)
        return false;

    clearBuffer_();
    return true;
}

void FxDelay::execOnBusDisconnectImpl_() {}

// NON_MATCHING: the compiler tests the channel count starting with the two-channel case instead of
// the six-channel case, and it schedules the two-channel loop body differently; the same helper
// functions are called with the same arguments and the same samples are computed.
void FxDelay::updateBusDataImpl_(s32 channel, void** buffers, s32 size, SampleFormat format,
                                 f32 gain, DeviceType device) {
    if (!mInitialized)
        return;

    void* channel_buffers[6];
    for (s32 i = 0; i < channel; ++i)
        channel_buffers[i] = buffers[i];

    if (channel == 6) {
        updateFx6ch_(static_cast<s32*>(channel_buffers[0]), static_cast<s32*>(channel_buffers[1]),
                     static_cast<s32*>(channel_buffers[2]), static_cast<s32*>(channel_buffers[3]),
                     static_cast<s32*>(channel_buffers[4]), static_cast<s32*>(channel_buffers[5]),
                     static_cast<u32>(size));
    } else if (channel == 4) {
        updateFx4ch_(static_cast<s32*>(channel_buffers[0]), static_cast<s32*>(channel_buffers[1]),
                     static_cast<s32*>(channel_buffers[2]), static_cast<s32*>(channel_buffers[3]),
                     static_cast<u32>(size));
    } else if (channel == 2) {
        s32* left = static_cast<s32*>(channel_buffers[0]);
        s32* right = static_cast<s32*>(channel_buffers[1]);

        const f32 feedback_l = mFeedback[0];
        const f32 feedback_r = mFeedback[1];
        const f32 out_gain_l = mCurrentOutGain[0];
        const f32 out_gain_r = mCurrentOutGain[1];
        const f32 coeff_a_l = mLpfCoeffA[0];
        const f32 coeff_a_r = mLpfCoeffA[1];
        const f32 coeff_b_l = mLpfCoeffB[0];
        const f32 coeff_b_r = mLpfCoeffB[1];

        for (u32 i = 0; i < static_cast<u32>(size); ++i, ++left, ++right) {
            const f32 in_l = static_cast<f32>(*left);
            const f32 in_r = static_cast<f32>(*right);

            StereoSample& state = mFilterStates[0];
            const f32 filtered_l = coeff_a_l * in_l + coeff_b_l * state.mLeft;
            const f32 filtered_r = coeff_a_r * in_r + coeff_b_r * state.mRight;
            state.mLeft = filtered_l;
            state.mRight = filtered_r;

            StereoSample& delayed = mDelayBuffers[0][mDelayIndex];
            const f32 delayed_l = delayed.mLeft;
            const f32 delayed_r = delayed.mRight;
            delayed.mLeft = filtered_l + feedback_l * delayed_l;
            delayed.mRight = filtered_r + feedback_r * delayed_r;

            *left = static_cast<s32>(out_gain_l * delayed_l);
            *right = static_cast<s32>(out_gain_r * delayed_r);

            if (++mDelayIndex >= mDelaySamples)
                mDelayIndex = 0;
        }
    }
}

// NON_MATCHING: the compiler schedules the low-pass filter and delay-line arithmetic of the two
// stereo pairs in a slightly different order and assigns the temporary values to different
// registers; the values computed and stored are identical.
void FxDelay::updateFx4ch_(s32* left0, s32* right0, s32* left1, s32* right1, u32 count) {
    const f32 feedback_l = mFeedback[0];
    const f32 feedback_r = mFeedback[1];
    const f32 out_gain_l = mCurrentOutGain[0];
    const f32 out_gain_r = mCurrentOutGain[1];
    const f32 coeff_a_l = mLpfCoeffA[0];
    const f32 coeff_a_r = mLpfCoeffA[1];
    const f32 coeff_b_l = mLpfCoeffB[0];
    const f32 coeff_b_r = mLpfCoeffB[1];

    for (u32 i = 0; i < count; ++i, ++left0, ++right0, ++left1, ++right1) {
        const f32 in0_l = static_cast<f32>(*left0);
        const f32 in0_r = static_cast<f32>(*right0);
        const f32 in1_l = static_cast<f32>(*left1);
        const f32 in1_r = static_cast<f32>(*right1);

        StereoSample& state0 = mFilterStates[0];
        const f32 filtered0_l = coeff_a_l * in0_l + coeff_b_l * state0.mLeft;
        const f32 filtered0_r = coeff_a_r * in0_r + coeff_b_r * state0.mRight;
        state0.mLeft = filtered0_l;
        state0.mRight = filtered0_r;

        StereoSample& state1 = mFilterStates[1];
        const f32 filtered1_l = coeff_a_l * in1_l + coeff_b_l * state1.mLeft;
        const f32 filtered1_r = coeff_a_r * in1_r + coeff_b_r * state1.mRight;
        state1.mLeft = filtered1_l;
        state1.mRight = filtered1_r;

        StereoSample& delayed0 = mDelayBuffers[0][mDelayIndex];
        const f32 delayed0_l = delayed0.mLeft;
        const f32 delayed0_r = delayed0.mRight;
        delayed0.mLeft = filtered0_l + feedback_l * delayed0_l;
        delayed0.mRight = filtered0_r + feedback_r * delayed0_r;

        StereoSample& delayed1 = mDelayBuffers[1][mDelayIndex];
        const f32 delayed1_l = delayed1.mLeft;
        const f32 delayed1_r = delayed1.mRight;
        delayed1.mLeft = filtered1_l + feedback_l * delayed1_l;
        delayed1.mRight = filtered1_r + feedback_r * delayed1_r;

        *left0 = static_cast<s32>(out_gain_l * delayed0_l);
        *right0 = static_cast<s32>(out_gain_r * delayed0_r);
        *left1 = static_cast<s32>(out_gain_l * delayed1_l);
        *right1 = static_cast<s32>(out_gain_r * delayed1_r);

        if (++mDelayIndex >= mDelaySamples)
            mDelayIndex = 0;
    }
}

// NON_MATCHING: the compiler interleaves the low-pass filter and delay-line arithmetic of the two
// stereo pairs in a different order, which also decides which adjacent stores are paired; the
// values computed and stored are identical.
void FxDelay::updateFx6ch_(s32* left0, s32* right0, s32* left1, s32* right1, s32* left2,
                           s32* right2, u32 count) {
    const f32 feedback_l = mFeedback[0];
    const f32 feedback_r = mFeedback[1];
    const f32 out_gain_l = mCurrentOutGain[0];
    const f32 out_gain_r = mCurrentOutGain[1];
    const f32 coeff_a_l = mLpfCoeffA[0];
    const f32 coeff_a_r = mLpfCoeffA[1];
    const f32 coeff_b_l = mLpfCoeffB[0];
    const f32 coeff_b_r = mLpfCoeffB[1];

    for (u32 i = 0; i < count; ++i, ++left0, ++right0, ++left1, ++right1, ++left2, ++right2) {
        const f32 in0_l = static_cast<f32>(*left0);
        const f32 in0_r = static_cast<f32>(*right0);
        const f32 in1_l = static_cast<f32>(*left1);
        const f32 in1_r = static_cast<f32>(*right1);

        StereoSample& state0 = mFilterStates[0];
        const f32 filtered0_l = coeff_a_l * in0_l + coeff_b_l * state0.mLeft;
        const f32 filtered0_r = coeff_a_r * in0_r + coeff_b_r * state0.mRight;
        state0.mLeft = filtered0_l;
        state0.mRight = filtered0_r;

        StereoSample& state1 = mFilterStates[1];
        const f32 filtered1_l = coeff_a_l * in1_l + coeff_b_l * state1.mLeft;
        const f32 filtered1_r = coeff_a_r * in1_r + coeff_b_r * state1.mRight;
        state1.mLeft = filtered1_l;
        state1.mRight = filtered1_r;

        StereoSample& delayed0 = mDelayBuffers[0][mDelayIndex];
        const f32 delayed0_l = delayed0.mLeft;
        const f32 delayed0_r = delayed0.mRight;
        delayed0.mLeft = filtered0_l + feedback_l * delayed0_l;
        delayed0.mRight = filtered0_r + feedback_r * delayed0_r;

        StereoSample& delayed1 = mDelayBuffers[1][mDelayIndex];
        const f32 delayed1_l = delayed1.mLeft;
        const f32 delayed1_r = delayed1.mRight;
        delayed1.mLeft = filtered1_l + feedback_l * delayed1_l;
        delayed1.mRight = filtered1_r + feedback_r * delayed1_r;

        *left0 = static_cast<s32>(out_gain_l * delayed0_l);
        *right0 = static_cast<s32>(out_gain_r * delayed0_r);
        *left1 = static_cast<s32>(out_gain_l * delayed1_l);
        *right1 = static_cast<s32>(out_gain_r * delayed1_r);
        *left2 = 0;
        *right2 = 0;

        if (++mDelayIndex >= mDelaySamples)
            mDelayIndex = 0;
    }
}

void FxDelay::genMessageImpl_(sead::hostio::Context* context) {
    // Host I/O is compiled out of release builds: the context setters below are empty inline
    // functions, so all the original message leaves behind is the formatting of the strings it
    // hands to the context.
    {
        sead::FixedSafeString<32> value;
        value.format("%f", mInitializeArg.mMaxDelay);
        context->addF32(value.cstr(), &mInitializeArg.mMaxDelay, "Min=0");
    }

    {
        sead::FixedSafeString<32> meta;
        meta.format("Min=0, Max=%f", mInitializeArg.mMaxDelay);
        context->addF32("Delay", &mParamSetter.mDelay, meta);
    }
}

}  // namespace aal
