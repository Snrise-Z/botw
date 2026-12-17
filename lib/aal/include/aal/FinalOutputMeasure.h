#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadColor.h>
#include <gfx/seadDrawContext.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include <time/seadTickSpan.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DeviceType.h"
#include "aal/IAudioFrameProcess.h"
#include "aal/SpeakerChannel.h"
#include "aal/WorkerTask.h"

namespace sead {
class Event;
class Heap;
class TextWriter;
}  // namespace sead

namespace aal {

class AudioFrameProcessMgr;
class DebugDrawer;
class WorkerThread;

/// Per-channel VU and loudness measurements for the final output of one device.
class FinalOutputMeasure : public WorkerTask, public IAudioFrameProcess, public sead::hostio::Node {
public:
    // clang-format off
    // The enum text is stringized verbatim, so the separators must not have spaces.
    SEAD_ENUM(VUMeterMode, RMS,EBU,DAT,EBU_Broadcast,SMPTE)
    SEAD_ENUM(LoudnessTarget, RMS,EBU,DAT)
    // clang-format on

    /// Layout drawInformation() uses to visualise the measurements.
    enum class InformationType {
        None,
        Simple,
        SimpleStereo,
        SimpleSurround,
        Full,
        // Slot 5 shares the full layout; nothing in the binary names it.
        Full2,
        VerticalSimple,
        VerticalStereo,
        VerticalSurround,
        VerticalSimpleLfe,
    };

    /// Argument used to configure the measurement window.
    struct InitializeArg {
        f32 mInterval;  // 0x00
    };

    /// One entry of the per-cell measurement history.
    struct BandData {
        f32 mMeanSquare;  // 0x00
        f32 mLoudness;    // 0x04
    };

    /// State of the two cascaded biquads of the K-weighting filter of one channel.
    struct KWeightingState {
        f32 mShelfDelay1;     // 0x00
        f32 mShelfDelay2;     // 0x04
        f32 mHighPassDelay1;  // 0x08
        f32 mHighPassDelay2;  // 0x0c
    };

    FinalOutputMeasure(DeviceType device);
    ~FinalOutputMeasure() override;

    void initialize(const InitializeArg& arg, sead::Heap* heap);
    void initialize(const InitializeArg& arg, sead::Heap* heap, WorkerThread* worker_thread,
                    AudioFrameProcessMgr* process_mgr);

    void finalize();
    void reset();
    void updateActivation();
    void calc();
    void activate();

    f32 getVU(SpeakerChannel channel) const;
    f32 getSamplePeak(SpeakerChannel channel) const;

    void workerThreadProc_(bool canceled) override;
    void audioFrameProcess_() override;

    void drawInformation(sead::DrawContext* context, sead::TextWriter* writer) const;
    void drawInformationSimple_(sead::DrawContext* context, sead::TextWriter* writer) const;
    void drawInformationSimpleStereo_(sead::DrawContext* context, sead::TextWriter* writer) const;
    void drawInformationSimpleSurround_(sead::DrawContext* context, sead::TextWriter* writer) const;
    void drawInformationFull_(sead::DrawContext* context, sead::TextWriter* writer) const;
    void drawInformationVerticalSimple_(sead::DrawContext* context, sead::TextWriter* writer) const;
    void drawInformationVerticalStereo_(sead::DrawContext* context, sead::TextWriter* writer) const;
    void drawInformationVerticalSurround_(sead::DrawContext* context,
                                          sead::TextWriter* writer) const;
    void drawInformationVerticalSimpleLFE_(sead::DrawContext* context,
                                           sead::TextWriter* writer) const;
    void writeLoudnessTextSimple_(sead::TextWriter* writer, const sead::SafeStringBase<char>& label,
                                  f32 value, LoudnessTarget target) const;
    void writeLoudnessText_(sead::TextWriter* writer, const sead::SafeStringBase<char>& label,
                            f32 value, f32 sub_value, LoudnessTarget target) const;
    void writeVUText_(sead::TextWriter* writer, const sead::SafeStringBase<char>& label, f32 value,
                      f32 sub_value) const;
    void drawMeterBar_(DebugDrawer* drawer, const sead::Vector2f& pos, const sead::Vector2f& size,
                       f32 value, f32 hold, f32 range_min, f32 range_max, f32 high_threshold,
                       f32 low_threshold, f32 marker) const;
    void drawMeterBarVertical_(DebugDrawer* drawer, const sead::Vector2f& pos,
                               const sead::Vector2f& size, f32 value, f32 hold, f32 range_min,
                               f32 range_max, f32 high_threshold, f32 low_threshold, f32 marker,
                               const sead::Color4f& color) const;

private:
    void analyze_();

    /// Accumulates the VU and K-weighted loudness mean squares of @p N interleaved channels.
    template <s32 N>
    void analyzeChannels_(s16* p, const s16* end, f32* vu_sums, f32* loudness_sums);

    /// Maps a virtual speaker channel to its index in the internal per-channel arrays.
    static s32 getChannelIndex_(SpeakerChannel channel);

    /// Converts the held maximum sample peak of a channel to dBFS.
    f32 getMaxSamplePeak_(SpeakerChannel channel) const;

    DeviceType mDeviceType;             // 0x30
    bool mInitialized;                  // 0x34
    bool mRegistered;                   // 0x35
    bool mPendingActivate;              // 0x36
    bool mEnabled;                      // 0x37
    s32 mNumSampleFrames;               // 0x38
    s16* mSampleBuffer;                 // 0x40
    sead::Buffer<f32> mHistory;         // 0x48
    sead::Buffer<BandData> mBandData;   // 0x58
    s32 mFrameIndex;                    // 0x68
    s32 mSamplesPerFrame;               // 0x6c
    s32 mFrameCount;                    // 0x70
    s32 mNumChannels;                   // 0x74
    s32 mWriteIndex;                    // 0x78
    bool mHistoryWrapped;               // 0x7c
    bool mLoudnessInProgress;           // 0x7d
    u8 _7e[2];                          // 0x7e
    s32 mNumCells;                      // 0x80
    s32 mHistoryIndex;                  // 0x84
    KWeightingState mFilterState[6];    // 0x88
    f32 mOverallVU;                     // 0xe8
    f32 mOverallPeak;                   // 0xec
    f32 mSilenceLevel;                  // 0xf0
    f32 mChannelVU[6];                  // 0xf4
    f32 mChannelPeak[6];                // 0x10c
    u8 _124[4];                         // 0x124
    WorkerThread* mWorkerThread;        // 0x128
    AudioFrameProcessMgr* mProcessMgr;  // 0x130
    sead::Event* mEvent;                // 0x138
    s16* mSinkBuffer;                   // 0x140
    u64 mSinkBufferSize;                // 0x148
    u64 mReserved;                      // 0x150
    bool mAlwaysEnabled;                // 0x158
    u8 _159[3];                         // 0x159
    InitializeArg mArg;                 // 0x15c
    InformationType mInformationType;   // 0x160
    sead::Vector2f mDrawBasePos;        // 0x164
    f32 mInfoScale;                     // 0x16c
    u16 mChannelMaskA;                  // 0x170
    u16 mChannelMaskB;                  // 0x172
    u16 mChannelMaskC;                  // 0x174
    u8 _176[2];                         // 0x176
    VUMeterMode mVUMeterMode;           // 0x178
    f32 mGreenRangeMin;                 // 0x17c
    f32 mGreenRangeMax;                 // 0x180
    f32 mYellowRangeMin;                // 0x184
    f32 mYellowRangeMax;                // 0x188
    f32 mRedRangeMin;                   // 0x18c
    f32 mRedRangeMax;                   // 0x190
    f32 mMaxVU[8];                      // 0x194
    f32 mMaxPeak[6];                    // 0x1b4
    f32 mHoldDuration;                  // 0x1cc
    f32 mHoldTimer;                     // 0x1d0
    f32 mVUYellowThreshold;             // 0x1d4
    f32 mVUGreenThreshold;              // 0x1d8
    f32 mVUMinLevel;                    // 0x1dc
    f32 mLoudnessThresholdA[3];         // 0x1e0
    f32 mLoudnessThresholdB[3];         // 0x1ec
    f32 mLoudnessThresholdC[3];         // 0x1f8
    sead::Color4f mColor;               // 0x204
    u8 _214[4];                         // 0x214
};
KSYS_CHECK_SIZE_NX150(FinalOutputMeasure, 0x218);

}  // namespace aal
