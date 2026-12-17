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

// Colour of the target marker line and of the two threshold marker lines of a meter bar.
const sead::Color4f cMarkerLineColor(0.8f, 0.4f, 0.4f, 1.0f);
const sead::Color4f cThresholdLineColor[] = {sead::Color4f::cRed, sead::Color4f::cYellow};

// Prints a level in the six characters a meter column of the vertical layouts is wide, or the
// silence marker when nothing is measured.
void printLevelText(sead::TextWriter* writer, f32 value) {
    if (value > cSilenceDb)
        writer->printf("%5.1f ", value);
    else
        writer->printf("-inf. ");
}

// Writes the labelled ticks of one meter range every five levels into the margin column that
// starts at @p x. @p base_y is the vertical centre of the labels and @p scale their spread.
void writeScaleTicks(sead::TextWriter* writer, f32 x, f32 base_y, f32 scale, f32 range_min,
                     f32 range_max) {
    const s32 first = static_cast<s32>(range_min);
    const s32 last = static_cast<s32>(range_max);
    for (s32 value = first; value <= last; ++value) {
        if (value % 5 != 0)
            continue;

        const f32 ratio = (static_cast<f32>(value) - range_min) / (range_max - range_min);
        writer->setCursorFromTopLeft(sead::Vector2f(x, base_y + scale * (1.0f - ratio)));
        writer->printf("%3d", value);
    }
}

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

inline f32 FinalOutputMeasure::getMaxSamplePeak_(SpeakerChannel channel) const {
    const f32 value = mMaxPeak[getChannelIndex_(channel)];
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
    case InformationType::Full2:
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

    sead::Vector2f pos = mDrawBasePos;
    const f32 bar_height = writer->mFont->getHeight() * writer->mScale.y;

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

// NON_MATCHING: the same instructions are emitted, but this build keeps the loudness target index
// in a plain stack slot instead of a spill slot and schedules the threshold loads and the
// drawMeterBar_() argument setup in a different order.
void FinalOutputMeasure::drawInformationSimpleStereo_(sead::DrawContext* context,
                                                      sead::TextWriter* writer) const {
    writer->mScale.set(0.8f, 0.8f);

    DebugDrawer drawer(writer);
    drawer.begin(context);

    sead::Vector2f pos = mDrawBasePos;
    const f32 bar_height = writer->mFont->getHeight() * writer->mScale.y;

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
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::FrontLeft),
        mMaxVU[getChannelIndex_(SpeakerChannel::FrontLeft) + 2], mYellowRangeMin, mYellowRangeMax,
        sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    pos.y += bar_height;
    drawMeterBar_(
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::FrontRight),
        mMaxVU[getChannelIndex_(SpeakerChannel::FrontRight) + 2], mYellowRangeMin, mYellowRangeMax,
        sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    drawer.end();

    writer->beginDraw();
    writer->setCursorFromTopLeft(mDrawBasePos);
    writeLoudnessTextSimple_(writer, "Moment ", mOverallVU, LoudnessTarget::RMS);
    writeLoudnessTextSimple_(writer, "Short  ", mOverallPeak, LoudnessTarget::EBU);

    const f32 vu_l = getVU(SpeakerChannel::FrontLeft);
    const sead::Vector2f cursor_l = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU L   ");
    if (vu_l > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_l > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_l);
    writer->mCursor = cursor_l;
    writer->printf("\n");

    const f32 vu_r = getVU(SpeakerChannel::FrontRight);
    const sead::Vector2f cursor_r = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU R   ");
    if (vu_r > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_r > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_r);
    writer->mCursor = cursor_r;
    writer->printf("\n");
    writer->endDraw();
}

// NON_MATCHING: the same instructions are emitted, but this build keeps the loudness target index
// in a plain stack slot instead of a spill slot, folds the constant hold-channel offset into the
// index instead of the address and schedules the threshold loads around the drawMeterBar_() calls
// in a different order.
void FinalOutputMeasure::drawInformationSimpleSurround_(sead::DrawContext* context,
                                                        sead::TextWriter* writer) const {
    writer->mScale.set(0.8f, 0.8f);

    DebugDrawer drawer(writer);
    drawer.begin(context);

    sead::Vector2f pos = mDrawBasePos;
    const f32 bar_height = writer->mFont->getHeight() * writer->mScale.y;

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
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::FrontLeft),
        mMaxVU[getChannelIndex_(SpeakerChannel::FrontLeft) + 2], mYellowRangeMin, mYellowRangeMax,
        sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    pos.y += bar_height;
    drawMeterBar_(
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::FrontRight),
        mMaxVU[getChannelIndex_(SpeakerChannel::FrontRight) + 2], mYellowRangeMin, mYellowRangeMax,
        sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    pos.y += bar_height;
    drawMeterBar_(
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::Center),
        mMaxVU[getChannelIndex_(SpeakerChannel::Center) + 2], mYellowRangeMin, mYellowRangeMax,
        sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    pos.y += bar_height;
    drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::LFE),
                  mMaxVU[getChannelIndex_(SpeakerChannel::LFE) + 2], mYellowRangeMin,
                  mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                  sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                  sead::Mathf::minNumber());
    pos.y += bar_height;
    drawMeterBar_(
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::RearLeft),
        mMaxVU[getChannelIndex_(SpeakerChannel::RearLeft) + 2], mYellowRangeMin, mYellowRangeMax,
        sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    pos.y += bar_height;
    drawMeterBar_(
        &drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(SpeakerChannel::RearRight),
        mMaxVU[getChannelIndex_(SpeakerChannel::RearRight) + 2], mYellowRangeMin, mYellowRangeMax,
        sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
        sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold), sead::Mathf::minNumber());
    drawer.end();

    writer->beginDraw();
    writer->setCursorFromTopLeft(mDrawBasePos);
    writeLoudnessTextSimple_(writer, "Moment ", mOverallVU, LoudnessTarget::RMS);
    writeLoudnessTextSimple_(writer, "Short  ", mOverallPeak, LoudnessTarget::EBU);

    const f32 vu_l = getVU(SpeakerChannel::FrontLeft);
    const sead::Vector2f cursor_l = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU L   ");
    if (vu_l > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_l > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_l);
    writer->mCursor = cursor_l;
    writer->printf("\n");

    const f32 vu_r = getVU(SpeakerChannel::FrontRight);
    const sead::Vector2f cursor_r = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU R   ");
    if (vu_r > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_r > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_r);
    writer->mCursor = cursor_r;
    writer->printf("\n");

    const f32 vu_c = getVU(SpeakerChannel::Center);
    const sead::Vector2f cursor_c = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU C   ");
    if (vu_c > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_c > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_c);
    writer->mCursor = cursor_c;
    writer->printf("\n");

    const f32 vu_lfe = getVU(SpeakerChannel::LFE);
    const sead::Vector2f cursor_lfe = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU LFE ");
    if (vu_lfe > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_lfe > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_lfe);
    writer->mCursor = cursor_lfe;
    writer->printf("\n");

    const f32 vu_ls = getVU(SpeakerChannel::RearLeft);
    const sead::Vector2f cursor_ls = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU LS  ");
    if (vu_ls > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_ls > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_ls);
    writer->mCursor = cursor_ls;
    writer->printf("\n");

    const f32 vu_rs = getVU(SpeakerChannel::RearRight);
    const sead::Vector2f cursor_rs = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", "VU RS  ");
    if (vu_rs > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (vu_rs > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%6.1f", vu_rs);
    writer->mCursor = cursor_rs;
    writer->printf("\n");
    writer->endDraw();
}

// NON_MATCHING: the code is the same, but this build spills the temporary speaker channel and
// loudness target objects to different stack slots, pairs the stores of the two-component
// vectors differently, picks a branch instead of a conditional move for the panel width and
// orders the loads around the drawMeterBar_() calls differently.
void FinalOutputMeasure::drawInformationFull_(sead::DrawContext* context,
                                              sead::TextWriter* writer) const {
    const f32 text_width = writer->mFont->getCharWidth(u'W') * writer->mScale.x * 34.0f;
    // The second full layout has the meter bars drawn to the right of the text.
    const f32 panel_width =
        mInformationType == InformationType::Full2 ? text_width + (mInfoScale + 10.0f) : text_width;

    s32 num_rows = 1;
    if (mChannelMaskA != 0)
        num_rows = sead::BitFlagUtil::countOnBit(mChannelMaskA) + 3;
    if (mChannelMaskB != 0)
        num_rows += sead::BitFlagUtil::countOnBit(mChannelMaskB) + 2;
    if (mChannelMaskC != 0)
        num_rows += sead::BitFlagUtil::countOnBit(mChannelMaskC) + 2;

    DebugDrawer drawer(writer);
    drawer.begin(context);

    drawer.drawRect(
        mDrawBasePos,
        sead::Vector2f(panel_width, writer->mFont->getHeight() * writer->mScale.y * num_rows),
        sead::Color4f(0.0f, 0.0f, 0.3f, 1.0f), true, sead::Color4f::cWhite);
    drawer.drawRect(mDrawBasePos,
                    sead::Vector2f(panel_width, writer->mFont->getHeight() * writer->mScale.y),
                    sead::Color4f(0.0f, 1.0f, 0.3f, 1.0f), false, sead::Color4f::cWhite);

    if (mInformationType == InformationType::Full2) {
        sead::Vector2f pos = mDrawBasePos;
        pos.x += text_width;
        const f32 bar_height = writer->mFont->getHeight() * writer->mScale.y;
        pos.y += bar_height;

        if (mChannelMaskA != 0) {
            pos.y += bar_height;

            if (mChannelMaskA & (1 << static_cast<s32>(LoudnessTarget::RMS))) {
                const LoudnessTarget target = LoudnessTarget::RMS;
                drawMeterBar_(
                    &drawer, pos, sead::Vector2f(mInfoScale, bar_height), mOverallVU, mMaxVU[0],
                    mGreenRangeMin, mGreenRangeMax,
                    sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                    sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                    mLoudnessThresholdC[target]);
                pos.y += bar_height;
            }
            if (mChannelMaskA & (1 << static_cast<s32>(LoudnessTarget::EBU))) {
                const LoudnessTarget target = LoudnessTarget::EBU;
                drawMeterBar_(
                    &drawer, pos, sead::Vector2f(mInfoScale, bar_height), mOverallPeak,
                    sead::Mathf::minNumber(), mGreenRangeMin, mGreenRangeMax,
                    sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                    sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
                    mLoudnessThresholdC[target]);
                pos.y += bar_height;
            }
            // The integrated loudness is only measured once the window is full, so it has no bar.
            if (mChannelMaskA & (1 << static_cast<s32>(LoudnessTarget::DAT)))
                pos.y += bar_height;
            pos.y += bar_height;
        }

        if (mChannelMaskB != 0) {
            pos.y += bar_height;

            if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::FrontLeft))) {
                const SpeakerChannel channel = SpeakerChannel::FrontLeft;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(channel),
                              mMaxVU[getChannelIndex_(channel) + 2], mYellowRangeMin,
                              mYellowRangeMax,
                              sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::FrontRight))) {
                const SpeakerChannel channel = SpeakerChannel::FrontRight;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(channel),
                              mMaxVU[getChannelIndex_(channel) + 2], mYellowRangeMin,
                              mYellowRangeMax,
                              sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::Center))) {
                const SpeakerChannel channel = SpeakerChannel::Center;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(channel),
                              mMaxVU[getChannelIndex_(channel) + 2], mYellowRangeMin,
                              mYellowRangeMax,
                              sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::LFE))) {
                const SpeakerChannel channel = SpeakerChannel::LFE;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(channel),
                              mMaxVU[getChannelIndex_(channel) + 2], mYellowRangeMin,
                              mYellowRangeMax,
                              sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::RearLeft))) {
                const SpeakerChannel channel = SpeakerChannel::RearLeft;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(channel),
                              mMaxVU[getChannelIndex_(channel) + 2], mYellowRangeMin,
                              mYellowRangeMax,
                              sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::RearRight))) {
                const SpeakerChannel channel = SpeakerChannel::RearRight;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height), getVU(channel),
                              mMaxVU[getChannelIndex_(channel) + 2], mYellowRangeMin,
                              mYellowRangeMax,
                              sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            pos.y += bar_height;
        }

        if (mChannelMaskC != 0) {
            pos.y += bar_height;

            if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::FrontLeft))) {
                const SpeakerChannel channel = SpeakerChannel::FrontLeft;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height),
                              getSamplePeak(channel), getMaxSamplePeak_(channel), mRedRangeMin,
                              mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::FrontRight))) {
                const SpeakerChannel channel = SpeakerChannel::FrontRight;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height),
                              getSamplePeak(channel), getMaxSamplePeak_(channel), mRedRangeMin,
                              mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::Center))) {
                const SpeakerChannel channel = SpeakerChannel::Center;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height),
                              getSamplePeak(channel), getMaxSamplePeak_(channel), mRedRangeMin,
                              mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::LFE))) {
                const SpeakerChannel channel = SpeakerChannel::LFE;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height),
                              getSamplePeak(channel), getMaxSamplePeak_(channel), mRedRangeMin,
                              mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::RearLeft))) {
                const SpeakerChannel channel = SpeakerChannel::RearLeft;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height),
                              getSamplePeak(channel), getMaxSamplePeak_(channel), mRedRangeMin,
                              mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
            if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::RearRight))) {
                const SpeakerChannel channel = SpeakerChannel::RearRight;
                drawMeterBar_(&drawer, pos, sead::Vector2f(mInfoScale, bar_height),
                              getSamplePeak(channel), getMaxSamplePeak_(channel), mRedRangeMin,
                              mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                              sead::Mathf::minNumber());
                pos.y += bar_height;
            }
        }
    }

    drawer.end();

    writer->beginDraw();
    writer->setCursorFromTopLeft(mDrawBasePos);
    writer->mColor = sead::Color4f::cWhite;
    writer->printf(" [FinalOutputMeasure: %s]\n", DeviceType::text(mDeviceType));

    if (mChannelMaskA != 0) {
        writer->mColor = sead::Color4f::cWhite;
        writer->printf(" [Loudness (LKFS)]\n");
        if (mChannelMaskA & (1 << static_cast<s32>(LoudnessTarget::RMS)))
            writeLoudnessText_(writer, "   Momentary  : ", mOverallVU, mMaxVU[0],
                               LoudnessTarget::RMS);
        if (mChannelMaskA & (1 << static_cast<s32>(LoudnessTarget::EBU)))
            writeLoudnessText_(writer, "   ShortTerm  : ", mOverallPeak, mMaxVU[1],
                               LoudnessTarget::EBU);
        if (mChannelMaskA & (1 << static_cast<s32>(LoudnessTarget::DAT))) {
            if (mLoudnessInProgress) {
                writer->mColor = sead::Color4f::cWhite;
                writer->printf("   Integrated : ... profiling\n");
            } else {
                writeLoudnessText_(writer, "   Integrated : ", mSilenceLevel, 0.0f,
                                   LoudnessTarget::DAT);
            }
        }
        writer->printf("\n");
    }

    if (mChannelMaskB != 0) {
        writer->mColor = sead::Color4f::cWhite;
        writer->printf(" [VU (%s)]\n", VUMeterMode::text(mVUMeterMode));

        const f32 vu_l = getVU(SpeakerChannel::FrontLeft);
        const f32 vu_r = getVU(SpeakerChannel::FrontRight);
        const f32 vu_c = getVU(SpeakerChannel::Center);
        const f32 vu_lfe = getVU(SpeakerChannel::LFE);
        const f32 vu_ls = getVU(SpeakerChannel::RearLeft);
        const f32 vu_rs = getVU(SpeakerChannel::RearRight);
        const f32 max_vu_l = mMaxVU[getChannelIndex_(SpeakerChannel::FrontLeft) + 2];
        const f32 max_vu_r = mMaxVU[getChannelIndex_(SpeakerChannel::FrontRight) + 2];
        const f32 max_vu_c = mMaxVU[getChannelIndex_(SpeakerChannel::Center) + 2];
        const f32 max_vu_lfe = mMaxVU[getChannelIndex_(SpeakerChannel::LFE) + 2];
        const f32 max_vu_ls = mMaxVU[getChannelIndex_(SpeakerChannel::RearLeft) + 2];
        const f32 max_vu_rs = mMaxVU[getChannelIndex_(SpeakerChannel::RearRight) + 2];

        if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::FrontLeft)))
            writeVUText_(writer, "   L          : ", vu_l, max_vu_l);
        if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::FrontRight)))
            writeVUText_(writer, "   R          : ", vu_r, max_vu_r);
        if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::Center)))
            writeVUText_(writer, "   C          : ", vu_c, max_vu_c);
        if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::LFE)))
            writeVUText_(writer, "   LFE        : ", vu_lfe, max_vu_lfe);
        if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::RearLeft)))
            writeVUText_(writer, "   Ls         : ", vu_ls, max_vu_ls);
        if (mChannelMaskB & (1 << static_cast<s32>(SpeakerChannel::RearRight)))
            writeVUText_(writer, "   Rs         : ", vu_rs, max_vu_rs);
        writer->printf("\n");
    }

    if (mChannelMaskC != 0) {
        writer->mColor = sead::Color4f::cWhite;
        writer->printf(" [Sample Peak (dBFS)]\n");

        const f32 peak_l = getSamplePeak(SpeakerChannel::FrontLeft);
        const f32 peak_r = getSamplePeak(SpeakerChannel::FrontRight);
        const f32 peak_c = getSamplePeak(SpeakerChannel::Center);
        const f32 peak_lfe = getSamplePeak(SpeakerChannel::LFE);
        const f32 peak_ls = getSamplePeak(SpeakerChannel::RearLeft);
        const f32 peak_rs = getSamplePeak(SpeakerChannel::RearRight);
        const f32 max_peak_l = getMaxSamplePeak_(SpeakerChannel::FrontLeft);
        const f32 max_peak_r = getMaxSamplePeak_(SpeakerChannel::FrontRight);
        const f32 max_peak_c = getMaxSamplePeak_(SpeakerChannel::Center);
        const f32 max_peak_lfe = getMaxSamplePeak_(SpeakerChannel::LFE);
        const f32 max_peak_ls = getMaxSamplePeak_(SpeakerChannel::RearLeft);
        const f32 max_peak_rs = getMaxSamplePeak_(SpeakerChannel::RearRight);

        if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::FrontLeft))) {
            const sead::Vector2f cursor = writer->mCursor;
            writer->mColor = sead::Color4f::cWhite;
            writer->printf("%s", "   L          : ");
            if (mVUMinLevel < peak_l)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf("%7.2f", peak_l);
            if (mVUMinLevel < max_peak_l)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf(" (%7.2f)", max_peak_l);
            writer->mCursor = cursor;
            writer->printf("\n");
        }
        if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::FrontRight))) {
            const sead::Vector2f cursor = writer->mCursor;
            writer->mColor = sead::Color4f::cWhite;
            writer->printf("%s", "   R          : ");
            if (mVUMinLevel < peak_r)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf("%7.2f", peak_r);
            if (mVUMinLevel < max_peak_r)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf(" (%7.2f)", max_peak_r);
            writer->mCursor = cursor;
            writer->printf("\n");
        }
        if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::Center))) {
            const sead::Vector2f cursor = writer->mCursor;
            writer->mColor = sead::Color4f::cWhite;
            writer->printf("%s", "   C          : ");
            if (mVUMinLevel < peak_c)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf("%7.2f", peak_c);
            if (mVUMinLevel < max_peak_c)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf(" (%7.2f)", max_peak_c);
            writer->mCursor = cursor;
            writer->printf("\n");
        }
        if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::LFE))) {
            const sead::Vector2f cursor = writer->mCursor;
            writer->mColor = sead::Color4f::cWhite;
            writer->printf("%s", "   LFE        : ");
            if (mVUMinLevel < peak_lfe)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf("%7.2f", peak_lfe);
            if (mVUMinLevel < max_peak_lfe)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf(" (%7.2f)", max_peak_lfe);
            writer->mCursor = cursor;
            writer->printf("\n");
        }
        if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::RearLeft))) {
            const sead::Vector2f cursor = writer->mCursor;
            writer->mColor = sead::Color4f::cWhite;
            writer->printf("%s", "   Ls         : ");
            if (mVUMinLevel < peak_ls)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf("%7.2f", peak_ls);
            if (mVUMinLevel < max_peak_ls)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf(" (%7.2f)", max_peak_ls);
            writer->mCursor = cursor;
            writer->printf("\n");
        }
        if (mChannelMaskC & (1 << static_cast<s32>(SpeakerChannel::RearRight))) {
            const sead::Vector2f cursor = writer->mCursor;
            writer->mColor = sead::Color4f::cWhite;
            writer->printf("%s", "   Rs         : ");
            if (mVUMinLevel < peak_rs)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf("%7.2f", peak_rs);
            if (mVUMinLevel < max_peak_rs)
                writer->mColor = sead::Color4f::cRed;
            else
                writer->mColor = sead::Color4f::cWhite;
            writer->printf(" (%7.2f)", max_peak_rs);
            writer->mCursor = cursor;
            writer->printf("\n");
        }
        writer->printf("\n");
    }

    writer->endDraw();
}

// Prints a labelled loudness level in the colour its target's thresholds select and restores the
// cursor so the following text starts at the same column.
// NON_MATCHING: the same instructions are emitted, but this build keeps the loudness target index
// in a local stack slot instead of a spill slot, allocates registers differently, schedules the
// colour stores and the string termination check in a different order and lowers the comparison
// against the lowest threshold to its ordered form.
void FinalOutputMeasure::writeLoudnessTextSimple_(sead::TextWriter* writer,
                                                  const sead::SafeStringBase<char>& label,
                                                  f32 value, LoudnessTarget target) const {
    const sead::Vector2f cursor = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", label.cstr());
    if (value > mLoudnessThresholdA[target])
        writer->mColor = sead::Color4f::cRed;
    else if (value > mLoudnessThresholdB[target])
        writer->mColor = sead::Color4f::cYellow;
    else if (value >= mLoudnessThresholdC[target])
        writer->mColor = sead::Color4f::cWhite;
    else
        writer->mColor = sead::Color4f(0.7f, 0.7f, 1.0f, 1.0f);
    writer->printf("%6.1f", value);
    writer->mCursor = cursor;
    writer->printf("\n");
}

// Prints a labelled loudness level together with the held level, except for the integrated target
// which only reports a single value. Each value picks its colour from the target's thresholds.
// NON_MATCHING: the same instructions are emitted, but this build keeps the loudness target index
// in a local stack slot instead of a spill slot, allocates registers differently, schedules the
// colour stores and the integrated-target check in a different order and lowers the comparisons
// against the lowest threshold to their ordered form.
void FinalOutputMeasure::writeLoudnessText_(sead::TextWriter* writer,
                                            const sead::SafeStringBase<char>& label, f32 value,
                                            f32 sub_value, LoudnessTarget target) const {
    const sead::Vector2f cursor = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", label.cstr());
    if (value > mLoudnessThresholdA[target])
        writer->mColor = sead::Color4f::cRed;
    else if (value > mLoudnessThresholdB[target])
        writer->mColor = sead::Color4f::cYellow;
    else if (value >= mLoudnessThresholdC[target])
        writer->mColor = sead::Color4f::cWhite;
    else
        writer->mColor = sead::Color4f(0.7f, 0.7f, 1.0f, 1.0f);
    writer->printf("%7.2f", value);
    if (target != LoudnessTarget::DAT) {
        if (sub_value > mLoudnessThresholdA[target])
            writer->mColor = sead::Color4f::cRed;
        else if (sub_value > mLoudnessThresholdB[target])
            writer->mColor = sead::Color4f::cYellow;
        else if (sub_value >= mLoudnessThresholdC[target])
            writer->mColor = sead::Color4f::cWhite;
        else
            writer->mColor = sead::Color4f(0.7f, 0.7f, 1.0f, 1.0f);
        writer->printf(" (%7.2f)", sub_value);
    }
    writer->mCursor = cursor;
    writer->printf("\n");
}

// Prints a labelled VU level and its held level, each coloured by the VU thresholds.
void FinalOutputMeasure::writeVUText_(sead::TextWriter* writer,
                                      const sead::SafeStringBase<char>& label, f32 value,
                                      f32 sub_value) const {
    const sead::Vector2f cursor = writer->mCursor;
    writer->mColor = sead::Color4f::cWhite;
    writer->printf("%s", label.cstr());
    if (value > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (value > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf("%7.2f", value);
    if (sub_value > mVUYellowThreshold)
        writer->mColor = sead::Color4f::cRed;
    else if (sub_value > mVUGreenThreshold)
        writer->mColor = sead::Color4f::cYellow;
    else
        writer->mColor = sead::Color4f::cWhite;
    writer->printf(" (%7.2f)", sub_value);
    writer->mCursor = cursor;
    writer->printf("\n");
}

// Draws one horizontal meter bar with ticks, threshold lines, the coloured level segments and the
// markers of the target and held levels.
// NON_MATCHING: the drawing logic is identical, but this build keeps the level, the held level and
// the threshold bounds in different stack slots, folds some of the zero components of the
// temporary vectors and schedules the stores, loads and draw arguments in a different order.
void FinalOutputMeasure::drawMeterBar_(DebugDrawer* drawer, const sead::Vector2f& pos,
                                       const sead::Vector2f& size, f32 value, f32 hold,
                                       f32 range_min, f32 range_max, f32 high_threshold,
                                       f32 low_threshold, f32 marker) const {
    if (range_max <= range_min)
        range_max = range_min + 1.0f;

    const sead::Color4f border_color(0.4f, 0.4f, 0.6f, 1.0f);

    drawer->drawRect(pos, size, sead::Color4f(0.0f, 0.0f, 1.0f, 0.2f), true, border_color);

    // Ticks at every five levels of the range, skipping the ticks on the edges of the bar.
    s32 first_level = static_cast<s32>(range_min);
    if (range_min == static_cast<f32>(first_level))
        ++first_level;
    const s32 last_level = static_cast<s32>(range_max);
    for (s32 level = first_level; level < last_level; ++level) {
        if (level % 5 != 0)
            continue;

        const f32 x =
            pos.x + (static_cast<f32>(level) - range_min) * size.x / (range_max - range_min);
        const sead::Vector2f from(x, pos.y);
        drawer->drawLine(from, from + sead::Vector2f(0.0f, 3.0f), border_color);
        const sead::Vector2f bottom(x, pos.y + size.y - 3.0f);
        drawer->drawLine(bottom, bottom + sead::Vector2f(0.0f, 3.0f), border_color);
    }

    // Vertical lines of the high and the low threshold.
    sead::Vector2f high_pos = pos;
    if (high_threshold < range_max) {
        high_pos.x = pos.x + (high_threshold - range_min) * size.x / (range_max - range_min);
        drawer->drawLine(high_pos, high_pos + sead::Vector2f(0.0f, size.y), cThresholdLineColor[0]);
    }
    sead::Vector2f low_pos = pos;
    if (low_threshold < range_max) {
        low_pos.x = pos.x + (low_threshold - range_min) * size.x / (range_max - range_min);
        drawer->drawLine(low_pos, low_pos + sead::Vector2f(0.0f, size.y), cThresholdLineColor[1]);
    }

    f32 filled = sead::Mathf::clamp(value, range_min, range_max);
    f32 held = hold;
    if (held != sead::Mathf::minNumber())
        held = sead::Mathf::clamp(held, range_min, range_max);

    // The part of the bar above a threshold is drawn in the threshold colour from the threshold
    // line rightwards; the rest below the lowest threshold is the green level bar.
    if (filled >= high_threshold) {
        const f32 above = filled - high_threshold;
        drawer->drawRect(sead::Vector2f(high_pos.x, pos.y + 1.0f),
                         sead::Vector2f(above * size.x / (range_max - range_min), size.y - 2.0f),
                         sead::Color4f::cRed, false, sead::Color4f::cGray);
        filled -= above;
    }
    if (filled >= low_threshold) {
        const f32 above = filled - low_threshold;
        drawer->drawRect(sead::Vector2f(low_pos.x, pos.y + 1.0f),
                         sead::Vector2f(above * size.x / (range_max - range_min), size.y - 2.0f),
                         sead::Color4f::cYellow, false, sead::Color4f::cGray);
        filled -= above;
    }
    drawer->drawRect(
        sead::Vector2f(pos.x, pos.y + 1.0f),
        sead::Vector2f((filled - range_min) * size.x / (range_max - range_min), size.y - 2.0f),
        sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f), false, sead::Color4f::cGray);

    // Vertical line of the target level.
    if (marker > sead::Mathf::minNumber()) {
        const f32 x = pos.x + (marker - range_min) * size.x / (range_max - range_min);
        const sead::Vector2f from(x, pos.y);
        drawer->drawLine(from, from + sead::Vector2f(0.0f, size.y), cMarkerLineColor);
    }

    // Vertical line of the held level, doubled when a hold duration is set.
    if (held != sead::Mathf::minNumber()) {
        const f32 x = pos.x + (held - range_min) * size.x / (range_max - range_min);
        const sead::Vector2f from(x, pos.y + 1.0f);
        const sead::Vector2f to = from + sead::Vector2f(0.0f, size.y - 2.0f);
        if (mHoldDuration == 0.0f) {
            drawer->drawLine(from, to, sead::Color4f(0.0f, 0.75f, 0.0f, 0.5f));
        } else {
            drawer->drawLine(from, to, sead::Color4f::cGreen);
            drawer->drawLine(from + sead::Vector2f(-1.0f, 0.0f), to + sead::Vector2f(-1.0f, 0.0f),
                             sead::Color4f::cGreen);
        }
    }
}

// Vertical counterpart of drawMeterBar_(): the level bars grow upwards and the given @p color fills
// the part of the bar below the lowest threshold.
// NON_MATCHING: the drawing logic is identical, but this build gives the temporary vectors and the
// hold colour their own stack slots in a larger frame, folds some of the zero components of the
// temporary vectors and schedules the loads and draw arguments in a different order.
void FinalOutputMeasure::drawMeterBarVertical_(DebugDrawer* drawer, const sead::Vector2f& pos,
                                               const sead::Vector2f& size, f32 value, f32 hold,
                                               f32 range_min, f32 range_max, f32 high_threshold,
                                               f32 low_threshold, f32 marker,
                                               const sead::Color4f& color) const {
    if (range_max <= range_min)
        range_max = range_min + 1.0f;

    const sead::Color4f border_color(0.4f, 0.4f, 0.6f, 1.0f);

    drawer->drawRect(pos, size, sead::Color4f(0.0f, 0.0f, 1.0f, 0.2f), true, border_color);

    // Ticks at every five levels of the range, skipping the ticks on the edges of the bar.
    s32 first_level = static_cast<s32>(range_min);
    if (range_min == static_cast<f32>(first_level))
        ++first_level;
    const s32 last_level = static_cast<s32>(range_max);
    for (s32 level = first_level; level < last_level; ++level) {
        if (level % 5 != 0)
            continue;

        const f32 ratio = (static_cast<f32>(level) - range_min) / (range_max - range_min);
        const f32 y = pos.y + (1.0f - ratio) * size.y;
        const sead::Vector2f from(pos.x, y);
        drawer->drawLine(from, from + sead::Vector2f(4.0f, 0.0f), border_color);
        const sead::Vector2f right(pos.x + size.x - 4.0f, y);
        drawer->drawLine(right, right + sead::Vector2f(4.0f, 0.0f), border_color);
    }

    // Horizontal lines of the high and the low threshold.
    sead::Vector2f high_pos = pos;
    if (high_threshold < range_max) {
        high_pos.y =
            pos.y + (1.0f - (high_threshold - range_min) / (range_max - range_min)) * size.y;
        drawer->drawLine(high_pos, high_pos + sead::Vector2f(size.x, 0.0f), cThresholdLineColor[0]);
    }
    sead::Vector2f low_pos = pos;
    if (low_threshold < range_max) {
        low_pos.y = pos.y + (1.0f - (low_threshold - range_min) / (range_max - range_min)) * size.y;
        drawer->drawLine(low_pos, low_pos + sead::Vector2f(size.x, 0.0f), cThresholdLineColor[1]);
    }

    f32 filled = sead::Mathf::clamp(value, range_min, range_max);
    f32 held = hold;
    if (held != sead::Mathf::minNumber())
        held = sead::Mathf::clamp(held, range_min, range_max);

    // The part of the bar above a threshold is drawn in the threshold colour from the threshold
    // line upwards; the rest below the lowest threshold is the given colour.
    if (filled >= high_threshold) {
        const f32 above = filled - high_threshold;
        const f32 height = above * size.y / (range_max - range_min);
        drawer->drawRect(sead::Vector2f(high_pos.x + 1.0f, high_pos.y - height),
                         sead::Vector2f(size.x - 2.0f, height), sead::Color4f::cRed, false,
                         sead::Color4f::cGray);
        filled -= above;
    }
    if (filled >= low_threshold) {
        const f32 above = filled - low_threshold;
        const f32 height = above * size.y / (range_max - range_min);
        drawer->drawRect(sead::Vector2f(low_pos.x + 1.0f, low_pos.y - height),
                         sead::Vector2f(size.x - 2.0f, height), sead::Color4f::cYellow, false,
                         sead::Color4f::cGray);
        filled -= above;
    }
    const f32 height = (filled - range_min) * size.y / (range_max - range_min);
    drawer->drawRect(sead::Vector2f(pos.x + 1.0f, pos.y + size.y - height),
                     sead::Vector2f(size.x - 2.0f, height), color, false, sead::Color4f::cGray);

    // Horizontal line of the target level.
    if (marker > sead::Mathf::minNumber()) {
        const f32 y = pos.y + (1.0f - (marker - range_min) / (range_max - range_min)) * size.y;
        const sead::Vector2f from(pos.x, y);
        drawer->drawLine(from, from + sead::Vector2f(size.x, 0.0f), cMarkerLineColor);
    }

    // Horizontal line of the held level, doubled when a hold duration is set.
    if (held != sead::Mathf::minNumber()) {
        const f32 y = pos.y + (1.0f - (held - range_min) / (range_max - range_min)) * size.y;
        const sead::Vector2f from(pos.x + 1.0f, y);
        const sead::Vector2f to = from + sead::Vector2f(size.x - 2.0f, 0.0f);
        sead::Color4f hold_color = color;
        if (mHoldDuration == 0.0f) {
            hold_color.a = 0.5f;
            drawer->drawLine(from, to, hold_color);
        } else {
            drawer->drawLine(from, to, hold_color);
            drawer->drawLine(from + sead::Vector2f(0.0f, 1.0f), to + sead::Vector2f(0.0f, 1.0f),
                             hold_color);
        }
    }
}

// NON_MATCHING: the same panel, meter bars and text are emitted, but this build computes all of the
// character derived layout widths up front instead of where they are first used, gives the panel
// sizes, the bar position, the bar size and the colour temporaries separate stack slots (the frame
// ends up larger), keeps the loudness target index in a different stack slot and schedules the
// loads and the drawMeterBarVertical_() arguments in a different order.
void FinalOutputMeasure::drawInformationVerticalSimple_(sead::DrawContext* context,
                                                        sead::TextWriter* writer) const {
    writer->mScale.set(0.7f, 0.7f);

    // The worst case VU level and held VU level over all six channels.
    f32 max_vu = sead::Mathf::minNumber();
    f32 max_vu_hold = sead::Mathf::minNumber();
    for (s32 i = 0; i < 6; ++i) {
        const SpeakerChannel channel = static_cast<SpeakerChannel>(i);
        max_vu = sead::Mathf::max(max_vu, getVU(channel));
        max_vu_hold = sead::Mathf::max(max_vu_hold, mMaxVU[getChannelIndex_(channel) + 2]);
    }

    // The worst case sample peak and held sample peak over all six channels.
    f32 max_peak = sead::Mathf::minNumber();
    f32 max_peak_hold = sead::Mathf::minNumber();
    for (s32 i = 0; i < 6; ++i) {
        const SpeakerChannel channel = static_cast<SpeakerChannel>(i);
        max_peak = sead::Mathf::max(max_peak, getSamplePeak(channel));
        max_peak_hold = sead::Mathf::max(max_peak_hold, getMaxSamplePeak_(channel));
    }

    const f32 char_width = writer->mFont->getCharWidth(u'W') * writer->mScale.x;
    // Margins and dividers are three characters wide, a group of meter bars eleven and a single
    // bar five; the group pitch leaves the gap to the next group.
    const f32 margin_width = char_width * 3.0f;
    const f32 group_width = char_width * 11.0f;
    const f32 group_pitch = char_width * 12.0f;
    const f32 bar_width = char_width * 5.0f;
    const f32 bar_pitch = char_width * 6.0f;

    DebugDrawer drawer(writer);
    drawer.begin(context);

    // Panel background: a margin, the loudness group, a divider, the combined channel group and a
    // closing margin.
    const sead::Vector2f margin_size(margin_width, mInfoScale + writer->mFont->getHeight() *
                                                                    writer->mScale.y * 2.0f);
    const sead::Vector2f group_size(group_width, mInfoScale + writer->mFont->getHeight() *
                                                                  writer->mScale.y * 2.0f);

    sead::Vector2f pos = mDrawBasePos;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_width;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);

    // The meter bars start below the row of numbers the levels are printed in. The two loudness
    // bars come first, then the combined VU and sample peak bars of all channels.
    pos.set(mDrawBasePos.x + margin_width,
            mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y);
    const sead::Vector2f bar_size(bar_width, mInfoScale);

    LoudnessTarget target = LoudnessTarget::RMS;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallVU, mMaxVU[0], mGreenRangeMin, mGreenRangeMax,
        sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    target = LoudnessTarget::EBU;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallPeak, sead::Mathf::minNumber(), mGreenRangeMin,
        mGreenRangeMax, sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    pos.x += margin_width;

    drawMeterBarVertical_(&drawer, pos, bar_size, max_vu, max_vu_hold, mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, max_peak, max_peak_hold, mRedRangeMin,
                          mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                          sead::Mathf::minNumber(), sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));

    drawer.end();

    // The levels are printed in the row above the bars, one six character field per bar.
    writer->beginDraw();
    sead::Vector2f cursor(mDrawBasePos.x + margin_width, mDrawBasePos.y);
    writer->setCursorFromTopLeft(cursor);
    printLevelText(writer, mOverallVU);
    printLevelText(writer, mOverallPeak);
    writer->printf("   ");
    printLevelText(writer, max_vu);
    printLevelText(writer, max_peak);

    // The legend of the columns goes below the panel.
    cursor.y += writer->mFont->getHeight() * writer->mScale.y;
    cursor.y += mInfoScale;
    writer->setCursorFromTopLeft(cursor);
    writer->printf(" MMT  ");
    writer->printf(" SHT  ");
    writer->printf("   ");
    writer->printf(" VU   ");
    writer->printf(" PK   ");

    // The scale of each meter range is written in a margin column, centred on the row of numbers:
    // the loudness range in the left margin, the VU range in the divider after the loudness group
    // and the sample peak range in the right margin.
    const f32 tick_y = mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y -
                       writer->mFont->getHeight() * writer->mScale.y * 0.5f;
    const f32 divider_x = mDrawBasePos.x + margin_width + group_pitch;
    const f32 right_margin_x = divider_x + margin_width + group_pitch - char_width;
    writeScaleTicks(writer, mDrawBasePos.x, tick_y, mInfoScale, mGreenRangeMin, mGreenRangeMax);
    writeScaleTicks(writer, divider_x, tick_y, mInfoScale, mYellowRangeMin, mYellowRangeMax);
    writeScaleTicks(writer, right_margin_x, tick_y, mInfoScale, mRedRangeMin, mRedRangeMax);

    writer->endDraw();
}

// NON_MATCHING: the same panel, meter bars and text are emitted, but this build gives the two
// panel sizes, the bar position, the bar size and the colour temporaries separate stack slots
// (the frame ends up 0x20 bytes larger), schedules the threshold and level loads around the
// drawMeterBarVertical_() calls in a different order and forms the offsets of the last two scale
// tick columns from the previous column in a different order.
void FinalOutputMeasure::drawInformationVerticalStereo_(sead::DrawContext* context,
                                                        sead::TextWriter* writer) const {
    writer->mScale.set(0.7f, 0.7f);

    const f32 char_width = writer->mFont->getCharWidth(u'W') * writer->mScale.x;
    // Margins and dividers are three characters wide, a group of meter bars eleven and a single
    // bar five; the group pitch leaves the gap to the next group.
    const f32 margin_width = char_width * 3.0f;
    const f32 group_width = char_width * 11.0f;
    const f32 group_pitch = char_width * 12.0f;
    const f32 bar_width = char_width * 5.0f;
    const f32 bar_pitch = char_width * 6.0f;

    DebugDrawer drawer(writer);
    drawer.begin(context);

    // Panel background: a margin, the loudness group, a divider, the two channel groups and a
    // closing margin.
    const sead::Vector2f margin_size(margin_width, mInfoScale + writer->mFont->getHeight() *
                                                                    writer->mScale.y * 2.0f);
    const sead::Vector2f group_size(group_width, mInfoScale + writer->mFont->getHeight() *
                                                                  writer->mScale.y * 2.0f);

    sead::Vector2f pos = mDrawBasePos;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_width;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);

    // The meter bars start below the row of numbers the levels are printed in. The two loudness
    // bars come first, then the VU and sample peak bars of the left and of the right channel.
    pos.set(mDrawBasePos.x + margin_width,
            mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y);
    const sead::Vector2f bar_size(bar_width, mInfoScale);

    LoudnessTarget target = LoudnessTarget::RMS;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallVU, mMaxVU[0], mGreenRangeMin, mGreenRangeMax,
        sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    target = LoudnessTarget::EBU;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallPeak, sead::Mathf::minNumber(), mGreenRangeMin,
        mGreenRangeMax, sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    pos.x += margin_width;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::FrontLeft),
                          mMaxVU[getChannelIndex_(SpeakerChannel::FrontLeft) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::FrontLeft),
                          getMaxSamplePeak_(SpeakerChannel::FrontLeft), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));
    pos.x += bar_pitch;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::FrontRight),
                          mMaxVU[getChannelIndex_(SpeakerChannel::FrontRight) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::FrontRight),
                          getMaxSamplePeak_(SpeakerChannel::FrontRight), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));

    drawer.end();

    // The levels are printed in the row above the bars, one six character field per bar.
    writer->beginDraw();
    writer->setCursorFromTopLeft(sead::Vector2f(mDrawBasePos.x + margin_width, mDrawBasePos.y));
    printLevelText(writer, mOverallVU);
    printLevelText(writer, mOverallPeak);
    writer->printf("   ");
    printLevelText(writer, getVU(SpeakerChannel::FrontLeft));
    printLevelText(writer, getSamplePeak(SpeakerChannel::FrontLeft));
    printLevelText(writer, getVU(SpeakerChannel::FrontRight));
    printLevelText(writer, getSamplePeak(SpeakerChannel::FrontRight));

    // The legend of the columns goes below the panel, at the end of the row of bars.
    pos.y += writer->mFont->getHeight() * writer->mScale.y;
    pos.y += mInfoScale;
    writer->setCursorFromTopLeft(pos);
    writer->printf(" MMT  ");
    writer->printf(" SHT  ");
    writer->printf("   ");
    writer->printf("VU-L  ");
    writer->printf("PK-L  ");
    writer->printf("VU-R  ");
    writer->printf("PK-R  ");

    // The scale of each meter range is written in a margin column, centred on the row of numbers:
    // the loudness range in the left margin, the VU range in the divider after the loudness group
    // and the sample peak range in the right margin.
    const f32 tick_y = mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y -
                       writer->mFont->getHeight() * writer->mScale.y * 0.5f;
    const f32 divider_x = mDrawBasePos.x + margin_width + group_pitch;
    const f32 right_margin_x = divider_x + margin_width + group_pitch * 2.0f - char_width;
    writeScaleTicks(writer, mDrawBasePos.x, tick_y, mInfoScale, mGreenRangeMin, mGreenRangeMax);
    writeScaleTicks(writer, divider_x, tick_y, mInfoScale, mYellowRangeMin, mYellowRangeMax);
    writeScaleTicks(writer, right_margin_x, tick_y, mInfoScale, mRedRangeMin, mRedRangeMax);

    writer->endDraw();
}

// NON_MATCHING: the same panel, meter bars and text are emitted, but this build computes all of the
// character derived layout widths up front instead of where they are first used, gives the panel
// sizes, bar position, bar size and colour temporaries separate stack slots (the frame ends up
// 0x20 bytes larger), keeps the loudness target index in a different stack slot and multiplies the
// group pitch by six instead of adding it repeatedly when it forms the right margin offset.
void FinalOutputMeasure::drawInformationVerticalSurround_(sead::DrawContext* context,
                                                          sead::TextWriter* writer) const {
    writer->mScale.set(0.7f, 0.7f);

    const f32 char_width = writer->mFont->getCharWidth(u'W') * writer->mScale.x;
    // Margins and dividers are three characters wide, a group of meter bars eleven and a single
    // bar five; the group pitch leaves the gap to the next group.
    const f32 margin_width = char_width * 3.0f;
    const f32 group_width = char_width * 11.0f;
    const f32 group_pitch = char_width * 12.0f;
    const f32 bar_width = char_width * 5.0f;
    const f32 bar_pitch = char_width * 6.0f;

    DebugDrawer drawer(writer);
    drawer.begin(context);

    // Panel background: a margin, the loudness group, a divider, the six channel groups and a
    // closing margin.
    const sead::Vector2f margin_size(margin_width, mInfoScale + writer->mFont->getHeight() *
                                                                    writer->mScale.y * 2.0f);
    const sead::Vector2f group_size(group_width, mInfoScale + writer->mFont->getHeight() *
                                                                  writer->mScale.y * 2.0f);

    sead::Vector2f pos = mDrawBasePos;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_width;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);

    // The meter bars start below the row of numbers the levels are printed in. The two loudness
    // bars come first, then the VU and sample peak bars of each channel.
    pos.set(mDrawBasePos.x + margin_width,
            mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y);
    const sead::Vector2f bar_size(bar_width, mInfoScale);

    LoudnessTarget target = LoudnessTarget::RMS;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallVU, mMaxVU[0], mGreenRangeMin, mGreenRangeMax,
        sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    target = LoudnessTarget::EBU;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallPeak, sead::Mathf::minNumber(), mGreenRangeMin,
        mGreenRangeMax, sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    pos.x += margin_width;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::FrontLeft),
                          mMaxVU[getChannelIndex_(SpeakerChannel::FrontLeft) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::FrontLeft),
                          getMaxSamplePeak_(SpeakerChannel::FrontLeft), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));
    pos.x += bar_pitch;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::FrontRight),
                          mMaxVU[getChannelIndex_(SpeakerChannel::FrontRight) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::FrontRight),
                          getMaxSamplePeak_(SpeakerChannel::FrontRight), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));
    pos.x += bar_pitch;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::RearLeft),
                          mMaxVU[getChannelIndex_(SpeakerChannel::RearLeft) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::RearLeft),
                          getMaxSamplePeak_(SpeakerChannel::RearLeft), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));
    pos.x += bar_pitch;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::RearRight),
                          mMaxVU[getChannelIndex_(SpeakerChannel::RearRight) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::RearRight),
                          getMaxSamplePeak_(SpeakerChannel::RearRight), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));
    pos.x += bar_pitch;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::Center),
                          mMaxVU[getChannelIndex_(SpeakerChannel::Center) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::Center),
                          getMaxSamplePeak_(SpeakerChannel::Center), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));
    pos.x += bar_pitch;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::LFE),
                          mMaxVU[getChannelIndex_(SpeakerChannel::LFE) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::LFE),
                          getMaxSamplePeak_(SpeakerChannel::LFE), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));

    drawer.end();

    // The levels are printed in the row above the bars, one six character field per bar.
    writer->beginDraw();
    sead::Vector2f cursor(mDrawBasePos.x + margin_width, mDrawBasePos.y);
    writer->setCursorFromTopLeft(cursor);
    printLevelText(writer, mOverallVU);
    printLevelText(writer, mOverallPeak);
    writer->printf("   ");
    for (s32 i = 0; i < 6; ++i) {
        const SpeakerChannel channel = static_cast<SpeakerChannel>(i);
        printLevelText(writer, getVU(channel));
        printLevelText(writer, getSamplePeak(channel));
    }

    // The legend of the columns goes below the panel.
    cursor.y += writer->mFont->getHeight() * writer->mScale.y;
    cursor.y += mInfoScale;
    writer->setCursorFromTopLeft(cursor);
    writer->printf(" MMT  ");
    writer->printf(" SHT  ");
    writer->printf("   ");
    writer->printf("VU-L  ");
    writer->printf("PK-L  ");
    writer->printf("VU-R  ");
    writer->printf("PK-R  ");
    writer->printf("VU-Ls ");
    writer->printf("PK-Ls ");
    writer->printf("VU-Rs ");
    writer->printf("PK-Rs ");
    writer->printf("VU-C  ");
    writer->printf("PK-C  ");
    writer->printf("VU-LF ");
    writer->printf("PK-LF ");

    // The scale of each meter range is written in a margin column, centred on the row of numbers:
    // the loudness range in the left margin, the VU range in the divider after the loudness group
    // and the sample peak range in the right margin.
    const f32 tick_y = mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y -
                       writer->mFont->getHeight() * writer->mScale.y * 0.5f;
    const f32 divider_x = mDrawBasePos.x + margin_width + group_pitch;
    const f32 right_margin_x = divider_x + margin_width + group_pitch * 6.0f - char_width;
    writeScaleTicks(writer, mDrawBasePos.x, tick_y, mInfoScale, mGreenRangeMin, mGreenRangeMax);
    writeScaleTicks(writer, divider_x, tick_y, mInfoScale, mYellowRangeMin, mYellowRangeMax);
    writeScaleTicks(writer, right_margin_x, tick_y, mInfoScale, mRedRangeMin, mRedRangeMax);

    writer->endDraw();
}

// NON_MATCHING: the same panel, meter bars and text are emitted, but this build computes the
// character derived layout widths up front instead of where they are first used, gives the panel
// sizes, the bar position, the bar size and the colour temporaries separate stack slots (the frame
// ends up 0x20 bytes larger) and schedules the loads and the drawMeterBarVertical_() arguments in
// a different order.
void FinalOutputMeasure::drawInformationVerticalSimpleLFE_(sead::DrawContext* context,
                                                           sead::TextWriter* writer) const {
    writer->mScale.set(0.7f, 0.7f);

    // The main channels are shown together: the worst case VU level and the worst case held VU
    // level over them. The LFE channel is measured separately and is not part of these.
    f32 max_vu = sead::Mathf::minNumber();
    f32 max_vu_hold = sead::Mathf::minNumber();
#pragma clang loop unroll(full)
    for (s32 i = 0; i < 5; ++i) {
        const SpeakerChannel channel = static_cast<SpeakerChannel>(i);
        max_vu = sead::Mathf::max(max_vu, getVU(channel));
        max_vu_hold = sead::Mathf::max(max_vu_hold, mMaxVU[getChannelIndex_(channel) + 2]);
    }

    // The worst case sample peak of the main channels and their held maxima.
    f32 max_peak = sead::Mathf::minNumber();
    f32 max_peak_hold = sead::Mathf::minNumber();
    for (s32 i = 0; i < 5; ++i) {
        const SpeakerChannel channel = static_cast<SpeakerChannel>(i);
        max_peak = sead::Mathf::max(max_peak, getSamplePeak(channel));
        max_peak_hold = sead::Mathf::max(max_peak_hold, getMaxSamplePeak_(channel));
    }

    const f32 char_width = writer->mFont->getCharWidth(u'W') * writer->mScale.x;
    // Margins and dividers are three characters wide, a group of meter bars eleven and a single
    // bar five; the group pitch leaves the gap to the next group.
    const f32 margin_width = char_width * 3.0f;
    const f32 group_width = char_width * 11.0f;
    const f32 group_pitch = char_width * 12.0f;
    const f32 bar_width = char_width * 5.0f;
    const f32 bar_pitch = char_width * 6.0f;

    DebugDrawer drawer(writer);
    drawer.begin(context);

    // Panel background: a margin, the loudness group, a divider, the main channel group, the LFE
    // group and a closing margin.
    const sead::Vector2f margin_size(margin_width, mInfoScale + writer->mFont->getHeight() *
                                                                    writer->mScale.y * 2.0f);
    const sead::Vector2f group_size(group_width, mInfoScale + writer->mFont->getHeight() *
                                                                  writer->mScale.y * 2.0f);

    sead::Vector2f pos = mDrawBasePos;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);
    pos.x += margin_width;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_pitch;
    drawer.drawRect(pos, group_size, mColor, false, sead::Color4f::cWhite);
    pos.x += group_width;
    drawer.drawRect(pos, margin_size, mColor, false, sead::Color4f::cWhite);

    // The meter bars start below the row of numbers the levels are printed in. The two loudness
    // bars come first, then the VU and sample peak bars of the main channels and of the LFE
    // channel.
    pos.set(mDrawBasePos.x + margin_width,
            mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y);
    const sead::Vector2f bar_size(bar_width, mInfoScale);

    LoudnessTarget target = LoudnessTarget::RMS;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallVU, mMaxVU[0], mGreenRangeMin, mGreenRangeMax,
        sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    target = LoudnessTarget::EBU;
    drawMeterBarVertical_(
        &drawer, pos, bar_size, mOverallPeak, sead::Mathf::minNumber(), mGreenRangeMin,
        mGreenRangeMax, sead::Mathf::max(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        sead::Mathf::min(mLoudnessThresholdA[target], mLoudnessThresholdB[target]),
        mLoudnessThresholdC[target], sead::Color4f(0.5f, 1.0f, 1.0f, 1.0f));
    pos.x += bar_pitch;
    pos.x += margin_width;

    drawMeterBarVertical_(&drawer, pos, bar_size, max_vu, max_vu_hold, mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, max_peak, max_peak_hold, mRedRangeMin,
                          mRedRangeMax, mVUMinLevel, sead::Mathf::maxNumber(),
                          sead::Mathf::minNumber(), sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));
    pos.x += bar_pitch;

    drawMeterBarVertical_(&drawer, pos, bar_size, getVU(SpeakerChannel::LFE),
                          mMaxVU[getChannelIndex_(SpeakerChannel::LFE) + 2], mYellowRangeMin,
                          mYellowRangeMax, sead::Mathf::max(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::min(mVUYellowThreshold, mVUGreenThreshold),
                          sead::Mathf::minNumber(), sead::Color4f(0.0f, 0.75f, 0.0f, 1.0f));
    pos.x += bar_pitch;
    drawMeterBarVertical_(&drawer, pos, bar_size, getSamplePeak(SpeakerChannel::LFE),
                          getMaxSamplePeak_(SpeakerChannel::LFE), mRedRangeMin, mRedRangeMax,
                          mVUMinLevel, sead::Mathf::maxNumber(), sead::Mathf::minNumber(),
                          sead::Color4f(0.8f, 0.4f, 0.2f, 1.0f));

    drawer.end();

    // The levels are printed in the row above the bars, one six character field per bar.
    writer->beginDraw();
    sead::Vector2f cursor(mDrawBasePos.x + margin_width, mDrawBasePos.y);
    writer->setCursorFromTopLeft(cursor);
    printLevelText(writer, mOverallVU);
    printLevelText(writer, mOverallPeak);
    writer->printf("   ");
    printLevelText(writer, max_vu);
    printLevelText(writer, max_peak);
    printLevelText(writer, getVU(SpeakerChannel::LFE));
    printLevelText(writer, getSamplePeak(SpeakerChannel::LFE));

    // The legend of the columns goes below the panel.
    cursor.y += writer->mFont->getHeight() * writer->mScale.y;
    cursor.y += mInfoScale;
    writer->setCursorFromTopLeft(cursor);
    writer->printf(" MMT  ");
    writer->printf(" SHT  ");
    writer->printf("   ");
    writer->printf(" VU   ");
    writer->printf(" PK   ");
    writer->printf("VU-LF ");
    writer->printf("PK-LF ");

    // The scale of each meter range is written in a margin column, centred on the row of numbers:
    // the loudness range in the left margin, the VU range in the divider after the loudness group
    // and the sample peak range in the right margin.
    const f32 tick_y = mDrawBasePos.y + writer->mFont->getHeight() * writer->mScale.y -
                       writer->mFont->getHeight() * writer->mScale.y * 0.5f;
    const f32 divider_x = mDrawBasePos.x + margin_width + group_pitch;
    const f32 right_margin_x = divider_x + margin_width + group_pitch * 2.0f - char_width;
    writeScaleTicks(writer, mDrawBasePos.x, tick_y, mInfoScale, mGreenRangeMin, mGreenRangeMax);
    writeScaleTicks(writer, divider_x, tick_y, mInfoScale, mYellowRangeMin, mYellowRangeMax);
    writeScaleTicks(writer, right_margin_x, tick_y, mInfoScale, mRedRangeMin, mRedRangeMax);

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

        // The original expands the K-weighting filter over the channels that contribute to the
        // loudness; the LFE channel has no weight and is not filtered.
#pragma clang loop unroll(full)
        for (s32 ch = 0; ch < N; ++ch) {
            if (cChannelWeight[ch] == 0.0f)
                continue;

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

// NON_MATCHING: register and stack slot assignment differ, the loads and stores of the channel
// loop are scheduled differently, and the channel count is tested in the opposite order
// (2 channels before 6).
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
