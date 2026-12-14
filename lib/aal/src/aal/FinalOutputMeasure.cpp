#include "aal/FinalOutputMeasure.h"

#include <cstring>

#include <basis/seadNew.h>
#include <math/seadMathCalcCommon.h>
#include <thread/seadEvent.h>
#include <thread/seadThread.h>

#include "aal/AudioFrameProcessMgr.h"
#include "aal/Settings.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"
#include "aal/WorkerThread.h"

namespace aal {

// Reference the enum's text table here to keep its text_ function emitted in this translation unit.
const char* getVUMeterModeEnumText(s32 idx) {
    return FinalOutputMeasure::VUMeterMode::text(idx);
}

// NON_MATCHING: the compiler coalesces adjacent zero and -100 stores into wider stores in a
// different grouping than the original and allocates registers differently. The code is otherwise
// identical.
FinalOutputMeasure::FinalOutputMeasure(DeviceType device)
    : mDeviceType(device), mDrawBasePos(sead::Vector2f::zero) {
    mSampleBuffer = nullptr;
    mNumHistory = 0;
    mNumCells = 600;
    mHistoryIndex = 0;
    mSilenceLevel = -100.0f;
    mAlwaysEnabled = true;
    mHistory = nullptr;
    mNumBands = 0;
    mInitialized = false;
    mRegistered = false;
    mPendingActivate = false;
    mEnabled = false;
    mNumSampleFrames = 0;
    mWriteIndex = 0;
    mHistoryWrapped = false;
    mLoudnessInProgress = false;
    mBandData = nullptr;
    mOverallVU = -100.0f;
    mOverallPeak = -100.0f;
    mFrameIndex = 0;
    mSamplesPerFrame = 0;
    mFrameCount = 0;
    mNumChannels = 0;
    mWorkerThread = nullptr;
    mProcessMgr = nullptr;
    mEvent = nullptr;
    mSinkBuffer = nullptr;
    mSinkBufferSize = 0;
    mReserved = 0;
    mArg = {};
    mIs48kHz = 0;
    mInfoScale = 250.0f;
    mVUMeterMode = VUMeterMode::SMPTE;
    mChannelMaskA = 0;
    mChannelMaskB = 0;
    mChannelMaskC = 0;
    mGreenRangeMin = -48.0f;
    mGreenRangeMax = -12.0f;
    mYellowRangeMin = -48.0f;
    mYellowRangeMax = 12.0f;
    mRedRangeMin = -60.0f;
    mRedRangeMax = 0.0f;
    mVUYellowThreshold = 2.0f;
    mVUMinLevel = -3.0f;
    mHoldDuration = 0.0f;
    mVUGreenThreshold = 0.0f;
    mColor = sead::Color4f(0.0f, 0.0f, 0.3f, 1.0f);
    memset(mFilterState, 0, sizeof(mFilterState));
    for (s32 i = 0; i < 6; ++i)
        mChannelVU[i] = -100.0f;
    for (s32 i = 0; i < 6; ++i)
        mChannelPeak[i] = 0.0f;
    for (s32 i = 0; i < 8; ++i)
        mMaxVU[i] = -100.0f;
    for (s32 i = 0; i < 6; ++i)
        mMaxPeak[i] = 0.0f;
    mHoldTimer = 0.0f;
    for (s32 i = 0; i < 3; ++i) {
        mLoudnessThresholdA[i] = -22.0f;
        mLoudnessThresholdB[i] = -23.0f;
        mLoudnessThresholdC[i] = -28.0f;
    }
}

FinalOutputMeasure::~FinalOutputMeasure() {
    finalize();
}

void FinalOutputMeasure::finalize() {
    if (!mInitialized)
        return;

    if (mProcessMgr)
        mProcessMgr->removeProcess(this);

    mRegistered = false;

    if (mWorkerThread) {
        while (getRefCount() > 0)
            sead::Thread::sleep(sead::TickSpan::makeFromMicroSeconds(100));
    }

    if (mSampleBuffer) {
        delete[] mSampleBuffer;
        mSampleBuffer = nullptr;
        mNumSampleFrames = 0;
    }
    if (mHistory) {
        delete[] mHistory;
        mHistory = nullptr;
        mNumHistory = 0;
    }
    if (mBandData) {
        delete[] mBandData;
        mBandData = nullptr;
        mNumBands = 0;
    }
    if (mEvent) {
        delete mEvent;
        mEvent = nullptr;
    }
    if (mSinkBuffer) {
        delete[] mSinkBuffer;
        mSinkBuffer = nullptr;
    }

    mInitialized = false;
}

void FinalOutputMeasure::initialize(const InitializeArg& arg, sead::Heap* heap) {
    initialize(arg, heap, nullptr, nullptr);
}

// NON_MATCHING: the compiler coalesces adjacent zero and -100 stores into wider stores in a
// different grouping than the original and allocates registers differently. The code is otherwise
// identical.
void FinalOutputMeasure::reset() {
    mEvent->wait();
    mLoudnessInProgress = false;
    mEvent->wait();

    mOverallVU = -100.0f;
    mOverallPeak = -100.0f;

    mWriteIndex = 0;
    mHistoryWrapped = false;
    mFrameIndex = 0;
    mSamplesPerFrame = 0;
    mFrameCount = 0;
    mNumChannels = 0;
    mLoudnessInProgress = false;
    mHistoryIndex = 0;

    const s32 num_sample_frames = mNumSampleFrames;
    for (s32 i = 0; i < num_sample_frames; ++i)
        mSampleBuffer[i] = 0;
    const s32 num_history = mNumHistory;
    for (s32 i = 0; i < num_history; ++i)
        mHistory[i] = 0;

    memset(mFilterState, 0, sizeof(mFilterState));

    for (s32 i = 0; i < 6; ++i) {
        mChannelVU[i] = -100.0f;
        mChannelPeak[i] = 0.0f;
    }
    for (s32 i = 0; i < 8; ++i)
        mMaxVU[i] = -100.0f;
    for (s32 i = 0; i < 6; ++i)
        mMaxPeak[i] = 0.0f;

    mHoldTimer = 0.0f;
}

// NON_MATCHING: this build shares the duplicated hold timer zeroing store between the two branches
// instead of emitting it on both paths; the code is otherwise identical.
void FinalOutputMeasure::calc() {
    if (!mRegistered) {
        if (!mPendingActivate)
            return;
        updateActivation();
        mPendingActivate = !mRegistered;
        return;
    }

    if (mHoldDuration > 0.0f) {
        mHoldTimer += SystemAccessor::getSettings()->getFrameDelta();
        if (mHoldTimer >= mHoldDuration) {
            for (s32 i = 0; i < 8; ++i)
                mMaxVU[i] = -100.0f;
            for (s32 i = 0; i < 6; ++i)
                mMaxPeak[i] = 0.0f;
            mHoldTimer = 0.0f;
        }
    } else {
        mHoldTimer = 0.0f;
    }

    mMaxVU[0] = sead::Mathf::max(mOverallVU, mMaxVU[0]);
    mMaxVU[1] = sead::Mathf::max(mOverallPeak, mMaxVU[1]);
    for (s32 i = 0; i < 6; ++i) {
        mMaxVU[i + 2] = sead::Mathf::max(mChannelVU[i], mMaxVU[i + 2]);
        mMaxPeak[i] = sead::Mathf::max(mChannelPeak[i], mMaxPeak[i]);
    }
}

void FinalOutputMeasure::activate() {
    mEnabled = true;
    updateActivation();
}

inline s32 FinalOutputMeasure::getChannelIndex_(SpeakerChannel channel) {
    switch (channel) {
    case SpeakerChannel::FrontLeft:
        return 1;
    case SpeakerChannel::FrontRight:
        return 0;
    case SpeakerChannel::RearLeft:
        return 5;
    case SpeakerChannel::RearRight:
        return 4;
    case SpeakerChannel::Center:
        return 2;
    case SpeakerChannel::LFE:
        return 3;
    }
    return 0;
}

f32 FinalOutputMeasure::getVU(SpeakerChannel channel) const {
    return mChannelVU[getChannelIndex_(channel)];
}

f32 FinalOutputMeasure::getSamplePeak(SpeakerChannel channel) const {
    const f32 value = mChannelPeak[getChannelIndex_(channel)];
    if (value == 0.0f)
        return -100.0f;
    return sead::MathCalcCommon<f32>::logTable(value) * 8.685889f;
}

void FinalOutputMeasure::workerThreadProc_(bool canceled) {
    analyze_();
}

}  // namespace aal
