#include "aal/FinalOutputMeasure.h"

#include <cstring>

#include <basis/seadNew.h>
#include <gfx/seadColor.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <thread/seadEvent.h>
#include <thread/seadThread.h>

// sead::TextWriter keeps the cursor, scale and colour it draws with private, so the members are
// opened up for this translation unit.
#define private public
#include <gfx/seadTextWriter.h>
#undef private

#include <devenv/seadFontMgr.h>

#include "nn/atk/SoundSystem.h"
#include "nn/atk/detail/HardwareManager.h"
#include "nn/atk/detail/Util.h"

#include "aal/AudioFrameProcessMgr.h"
#include "aal/DebugDrawer.h"
#include "aal/Settings.h"
#include "aal/System.h"
#include "aal/SystemAccessor.h"
#include "aal/WorkerThread.h"

namespace aal {

namespace {

// Mono frames kept in the sample window that the per-channel analysis runs over.
constexpr s32 cNumSampleFrames = 0x39a80;
// Entries kept in the per-cell measurement history.
constexpr s32 cNumHistoryEntries = 30;

// Frames per channel the sample ring buffer holds.
constexpr s32 cRingFrames = 38400;
// Length of the window the per-channel analysis runs over (0.4 s at 48 kHz).
constexpr s32 cAnalysisFrames = 19200;
// Length of the window the VU mean square of a channel is accumulated over (0.3 s).
constexpr s32 cVUFrames = 14400;
// Length of the window the sample peak of a channel is tracked over (0.1 s).
constexpr s32 cPeakFrames = 4800;
// Distance the analysis window advances by per analyze_() call (0.1 s).
constexpr s32 cAnalysisStep = 4800;

// 16-bit samples are scaled to [-1, 1] before they are analysed.
constexpr f32 cSampleScale = 1.0f / 32768.0f;

// Coefficients of the K-weighting filter (high shelf followed by an RLB high pass).
constexpr f32 cShelfPole1 = 1.6906593f;
constexpr f32 cShelfPole2 = 0.73248076f;
constexpr f32 cShelfZero0 = 1.5351249f;
constexpr f32 cShelfZero1 = 2.6916962f;
constexpr f32 cShelfZero2 = 1.1983929f;
constexpr f32 cHighPassPole1 = 1.9900475f;
constexpr f32 cHighPassPole2 = 0.99007225f;

// 20 * log10(e) scales the natural logarithm of an amplitude to dB, 10 * log10(e) that of a power.
constexpr f32 cAmplitudeToDb = 8.685889f;
constexpr f32 cPowerToDb = 4.3429446f;
// Offset that turns the K-weighted loudness of BS.1770 into LKFS.
constexpr f32 cLoudnessOffset = -0.691f;
// Value reported instead of silence.
constexpr f32 cSilenceDb = -100.0f;
// Loudness below which the measurement is not recorded.
constexpr f32 cRecordingThreshold = -70.0f;

// Reference level the VU meter reads zero at, per VUMeterMode.
constexpr f32 cVUMeterReference[] = {0.0f, -14.0f, -16.0f, -18.0f, -20.0f};
// Weight of each channel in the loudness sum; the LFE channel is not counted.
constexpr f32 cChannelWeight[] = {1.0f, 1.0f, 1.0f, 0.0f, 1.41f, 1.41f};

}  // namespace

// Reference the enum's text table here to keep its text_ function emitted in this translation unit.
const char* getVUMeterModeEnumText(s32 idx) {
    return FinalOutputMeasure::VUMeterMode::text(idx);
}

// NON_MATCHING: the same values are initialised, but the compiler groups the zeros of the flags
// and indices and the -100 dB levels into wider stores differently from the original, picks
// different registers for the constants and orders the remaining stores differently.
FinalOutputMeasure::FinalOutputMeasure(DeviceType device)
    : mDeviceType(device), mDrawBasePos(sead::Vector2f::zero) {
    mSampleBuffer = nullptr;
    mNumCells = 600;
    mHistoryIndex = 0;
    mSilenceLevel = -100.0f;
    mAlwaysEnabled = true;
    mInitialized = false;
    mRegistered = false;
    mPendingActivate = false;
    mEnabled = false;
    mNumSampleFrames = 0;
    mWriteIndex = 0;
    mHistoryWrapped = false;
    mLoudnessInProgress = false;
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
    mInformationType = InformationType::None;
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
    mHistory.freeBuffer();
    mBandData.freeBuffer();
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

void FinalOutputMeasure::initialize(const InitializeArg& arg, sead::Heap* heap,
                                    WorkerThread* worker_thread,
                                    AudioFrameProcessMgr* process_mgr) {
    if (mInitialized)
        return;

    // mInterval is given in seconds; the measurement window is made of 100 ms cells.
    mNumCells = sead::Mathi::max(static_cast<s32>(arg.mInterval * 1000.0f) / 100, 1);
    mArg = arg;

    s16* sample_buffer = new (heap, 0x40, std::nothrow) s16[cNumSampleFrames];
    if (sample_buffer != nullptr) {
        mNumSampleFrames = cNumSampleFrames;
        mSampleBuffer = sample_buffer;
    }

    f32* history = new (heap, 0x8, std::nothrow) f32[cNumHistoryEntries];
    if (history != nullptr)
        mHistory.setBuffer(cNumHistoryEntries, history);

    if (mNumCells >= 1) {
        const s32 num_cells = mNumCells;
        BandData* band_data = new (heap, 0x8, std::nothrow) BandData[num_cells];
        if (band_data != nullptr)
            mBandData.setBuffer(num_cells, band_data);
    }

    if (worker_thread == nullptr)
        worker_thread = System::instance()->getWorkerThread();
    mWorkerThread = worker_thread;

    if (process_mgr == nullptr)
        process_mgr = System::instance()->getAudioFrameProcessMgr();
    mProcessMgr = process_mgr;

    mEvent = new (heap, 0x8) sead::Event();
    mEvent->initialize(true);
    mEvent->setSignal();

    mSinkBufferSize = nn::atk::SoundSystem::GetRendererSampleCount() *
                      nn::atk::SoundSystem::GetRendererChannelCountMax();
    mSinkBuffer = new (heap, 0x8) s16[mSinkBufferSize];

    mChannelMaskA |= 0x7;
    mChannelMaskB |= 0x3f;
    mChannelMaskC |= 0x3f;

    reset();
    mInitialized = true;
    updateActivation();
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
    const s32 num_history = mHistory.size();
    for (s32 i = 0; i < num_history; ++i)
        mHistory(i) = 0.0f;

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

void FinalOutputMeasure::updateActivation() {
    const bool hardware_supports_48khz =
        nn::atk::detail::Util::Singleton<nn::atk::detail::driver::HardwareManager>::GetInstance()
                ->getSampleRate() == 48000 &&
        mInformationType != InformationType::None;

    if (hardware_supports_48khz || mAlwaysEnabled) {
        if (!mRegistered && nn::atk::SoundSystem::GetCircularBufferSinkBufferSize() != 0) {
            if (mProcessMgr == nullptr) {
                mProcessMgr = System::instance()->getAudioFrameProcessMgr();
                if (mProcessMgr == nullptr) {
                    mPendingActivate = true;
                    return;
                }
            }
            reset();
            mRegistered = mProcessMgr->addProcess(this);
        }
    } else if (mEnabled) {
        if (!mRegistered && nn::atk::SoundSystem::GetCircularBufferSinkBufferSize() != 0) {
            if (mProcessMgr == nullptr) {
                mProcessMgr = System::instance()->getAudioFrameProcessMgr();
                if (mProcessMgr == nullptr) {
                    mPendingActivate = true;
                    return;
                }
            }
            reset();
            mRegistered = mProcessMgr->addProcess(this);
        }
    } else if (mRegistered) {
        if (mProcessMgr)
            mProcessMgr->removeProcess(this);
        mRegistered = false;
    }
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

void FinalOutputMeasure::drawInformation(sead::DrawContext* context,
                                         sead::TextWriter* writer) const {
    switch (mInformationType) {
    case InformationType::Simple:
        drawInformationSimple_(context, writer);
        break;
    case InformationType::SimpleStereo:
        drawInformationSimpleStereo_(context, writer);
        break;
    case InformationType::SimpleSurround:
        drawInformationSimpleSurround_(context, writer);
        break;
    case InformationType::Full:
    case InformationType::FullWide:
        drawInformationFull_(context, writer);
        break;
    case InformationType::VerticalSimple:
        drawInformationVerticalSimple_(context, writer);
        break;
    case InformationType::VerticalStereo:
        drawInformationVerticalStereo_(context, writer);
        break;
    case InformationType::VerticalSurround:
        drawInformationVerticalSurround_(context, writer);
        break;
    case InformationType::VerticalSimpleLfe:
        drawInformationVerticalSimpleLFE_(context, writer);
        break;
    default:
        break;
    }
}

// NON_MATCHING: the same instructions are emitted, but this build keeps the loudness target index
// in a local stack slot instead of a spill slot, allocates registers differently and schedules the
// loads around the drawMeterBar_() calls in a different order.
void FinalOutputMeasure::drawInformationSimple_(sead::DrawContext* context,
                                                sead::TextWriter* writer) const {
    writer->mScale.set(0.8f, 0.8f);

    f32 max_vu = sead::Mathf::minNumber();
    f32 max_peak = sead::Mathf::minNumber();
    for (s32 i = 0; i < 6; ++i) {
        max_vu = sead::Mathf::max(max_vu, getVU(static_cast<SpeakerChannel>(i)));
        max_peak = sead::Mathf::max(max_peak,
                                    mMaxVU[getChannelIndex_(static_cast<SpeakerChannel>(i)) + 2]);
    }

    DebugDrawer drawer(writer);
    drawer.begin(context);

    const f32 bar_height = writer->mFont->getHeight() * writer->mScale.y;
    sead::Vector2f pos = mDrawBasePos;

    LoudnessTarget target = LoudnessTarget::RMS;
    drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), mOverallVU, mMaxVU[0],
                  mGreenRangeMin, mGreenRangeMax,
                  sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                  sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                  mLoudnessThresholdC[target]);
    pos.y += bar_height;
    target = LoudnessTarget::EBU;
    drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), mOverallPeak,
                  sead::Mathf::minNumber(), mGreenRangeMin, mGreenRangeMax,
                  sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                  sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                  mLoudnessThresholdC[target]);
    pos.y += bar_height;
    drawMeterBar_(
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), max_vu, max_peak, mYellowRangeMin,
        mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    drawer.end();

    writer->beginDraw();
    writer->setCursorFromTopLeft(mDrawBasePos);
    writeLoudnessTextSimple_(writer, "Moment ", mOverallVU, LoudnessTarget::RMS);
    writeLoudnessTextSimple_(writer, "Short  ", mOverallPeak, LoudnessTarget::EBU);

    const sead::Vector2f cursor = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "Max VU ");
    if (max_vu > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (max_vu > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", max_vu);
    writer->mCursor = cursor;
    writer->printf("\n");
    writer->endDraw();
}

// Accumulates the VU and loudness mean squares of @p N channels over the analysis window, which
// starts at @p p inside the sample ring buffer and wraps around at @p end.
template <s32 N>
KSYS_ALWAYS_INLINE void FinalOutputMeasure::analyzeChannels_(s16* p, const s16* end, f32* vu_sums,
                                                             f32* loudness_sums) {
    for (s32 i = 0; i < cAnalysisFrames; ++i) {
        f32 samples[N];
        for (s32 ch = 0; ch < N; ++ch)
            samples[ch] = static_cast<f32>(p[ch]) * cSampleScale;

        if (i < cVUFrames) {
            for (s32 ch = 0; ch < N; ++ch)
                vu_sums[ch] += samples[ch] * samples[ch];
            if (i < cPeakFrames) {
                for (s32 ch = 0; ch < N; ++ch)
                    mChannelPeak[ch] =
                        sead::Mathf::max(mChannelPeak[ch], sead::Mathf::abs(samples[ch]));
            }
        }

        // The original expands the K-weighting filter over every channel of the frame.
#pragma clang loop unroll(full)
        for (s32 ch = 0; ch < N; ++ch) {
            KWeightingState& state = mFilterState[ch];
            const f32 shelf =
                samples[ch] + state.mShelfDelay1 * cShelfPole1 - state.mShelfDelay2 * cShelfPole2;
            const f32 high_pass = shelf * cShelfZero0 - state.mShelfDelay1 * cShelfZero1 +
                                  state.mShelfDelay2 * cShelfZero2 +
                                  state.mHighPassDelay1 * cHighPassPole1 -
                                  state.mHighPassDelay2 * cHighPassPole2;
            const f32 weighted = high_pass - 2.0f * state.mHighPassDelay1 + state.mHighPassDelay2;
            state.mShelfDelay2 = state.mShelfDelay1;
            state.mShelfDelay1 = shelf;
            state.mHighPassDelay2 = state.mHighPassDelay1;
            state.mHighPassDelay1 = high_pass;
            loudness_sums[ch] += weighted * weighted;
        }

        p += N;
        if (p >= end)
            p = mSampleBuffer;
    }
}

// NON_MATCHING: the arithmetic per channel is identical, but this build assigns registers and
// stack slots differently, schedules the loads and stores of the channel loop differently and
// tests the channel count in the opposite order (2 channels before 6). The original keeps the
// 2-channel VU and peak accumulators in registers and only stores a copy every iteration, while
// here they are read back from the stack.
void FinalOutputMeasure::analyze_() {
    memset(mFilterState, 0, sizeof(mFilterState));
    for (s32 i = 0; i < 6; ++i)
        mChannelPeak[i] = 0.0f;

    const s32 num_channels = mNumChannels;
    if (num_channels == 0)
        return;

    f32 vu_sums[6] = {};
    f32 loudness_sums[6] = {};

    s16* p = mSampleBuffer + num_channels * mSamplesPerFrame;
    const s16* end = mSampleBuffer + num_channels * cRingFrames;
    switch (num_channels) {
    case 6:
        analyzeChannels_<6>(p, end, vu_sums, loudness_sums);
        break;
    case 2:
        analyzeChannels_<2>(p, end, vu_sums, loudness_sums);
        break;
    default:
        return;
    }

    f32 total = 0.0f;
    for (s32 i = 0; i < mNumChannels; ++i) {
        loudness_sums[i] /= static_cast<f32>(cAnalysisFrames);
        vu_sums[i] /= static_cast<f32>(cVUFrames);
        const f32 rms = sead::Mathf::sqrt(vu_sums[i]);
        if (rms == 0.0f)
            mChannelVU[i] = cSilenceDb;
        else
            mChannelVU[i] = sead::MathCalcCommon<f32>::logTable(rms) * cAmplitudeToDb -
                            cVUMeterReference[mVUMeterMode];
        loudness_sums[i] *= cChannelWeight[i];
        total += loudness_sums[i];
    }

    f32 loudness;
    if (total == 0.0f)
        loudness = cSilenceDb;
    else
        loudness = sead::MathCalcCommon<f32>::logTable(total) * cPowerToDb + cLoudnessOffset;

    mOverallVU = loudness;
    mHistory[mWriteIndex] = total;
    if (++mWriteIndex >= mHistory.size()) {
        mWriteIndex = 0;
        mHistoryWrapped = true;
    }

    if (mHistoryWrapped) {
        f32 sum = 0.0f;
        for (s32 i = 0; i < mHistory.size(); ++i)
            sum += mHistory[i];
        const f32 average = sum / static_cast<f32>(mHistory.size());
        if (average == 0.0f)
            mOverallPeak = cSilenceDb;
        else
            mOverallPeak =
                sead::MathCalcCommon<f32>::logTable(average) * cPowerToDb + cLoudnessOffset;
    }

    if (mLoudnessInProgress && mHistoryIndex < mBandData.size() &&
        mOverallVU > cRecordingThreshold) {
        mBandData[mHistoryIndex].mMeanSquare = total;
        mBandData[mHistoryIndex].mLoudness = mOverallVU;
        if (++mHistoryIndex >= mBandData.size())
            mLoudnessInProgress = false;
    }

    mSamplesPerFrame += cAnalysisStep;
    if (mSamplesPerFrame >= cRingFrames)
        mSamplesPerFrame = 0;
}

}  // namespace aal
