#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>

#include "aal/DebuggerResult.h"
#include "aal/Handle.h"
#include "aal/SoundController.h"
#include "aal/SoundParam.h"
#include "aal/SpatialSetting.h"
#include "aal/SpeakerChannel.h"
#include "aal/VirtualizeMode.h"
#include "xlink2/xlink2ResourceAccessorSLink.h"

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

struct SpatialCalcResult;

class Arbiter;
class AssetInfo;
class Emitter;
class Handle;
class ISpeakerBalanceSupplier;
class MarkerController;
class PlayingStateController;
class SimpleTimedFader;
class SoundGroup;
class SoundSourceUnifier;
class SoundSourceUnifierSource;
class SpatialCalculator;
class SpatialPlayingParam;
class SpeakerChannelVolume;

/// Bit mask reported to the debugger when a sound source is virtualised. The individual values
/// are not modelled yet.
enum class DebuggerResult : u32;

/// A sound source. Only the members and methods used by decompiled code are modelled.
class SoundSource {
public:
    struct SetupInfo {
        /* 0x00 */ SoundGroup* mSoundGroup;
        /* 0x08 */ void* mOverride;
        /* 0x10 */ u16 mFlags;
    };

    enum class State : s32 {
        None = 0,
        StartDelay = 1,
        Playing = 2,
        PlayingStarted = 3,
        PlayingActive = 4,
        StopRequested = 5,
        Stopping = 6,
        Stopped = 7,
        PlayingVirtualized = 8,
    };

    /// Identifies which subsystem virtualised a sound source. The value is the index of the bit
    /// set in the virtualisation mask.
    SEAD_ENUM(VirtualizedBy, Spatial, ActiveSoundLimit, GroupSoundLimit)

    SoundSource();
    virtual ~SoundSource();

    static void initPlayer();
    void initialize(sead::Heap* heap);
    s32 setup(const AssetInfo& info, const SetupInfo* setupInfo);
    void finalize();
    void reset();
    void spatialCalc();
    void calc();
    void kill();
    void stop(f32 fade_out_time, f32 rate);
    void stopForce();
    void execOnDestroyWaveAsset(u64 assetId, u64 waveId, bool unknown1, bool unknown2);
    void detachSoundGroup();
    void execOnFinalizeEmitter();
    bool isAttachedSound() const;

    void pause(bool paused, f32 fade_time);
    void pause(sead::BitFlag<u8> flags, bool paused, f32 fade_time);
    void setTrackVolume(sead::BitFlag<u32> flags, f32 volume);
    bool setStartDelayTime(f32 time);
    bool setFadeInTime(f32 time);
    bool setReleaseCurveType(FadeCurveType curve_type);
    bool setVirtualizeMode(VirtualizeMode mode);
    bool setSpeakerBalanceSupplier(ISpeakerBalanceSupplier* supplier);
    bool isVirtualized() const;
    bool isVirtualized(VirtualizedBy by) const;
    bool virtualize(VirtualizedBy by, DebuggerResult result);
    void unvirtualize(VirtualizedBy by);
    bool canVirtualize() const;
    void setPriority(f32 priority);
    f32 getFadeInTimeIfBeforePlaying() const;
    s32 getChannelNum(s32 channel_index) const;
    s32 getPlaySamplePosition() const;
    f32 getAggregatedPriority() const;
    const AssetInfo* getAssetInfo() const;
    const char* getAssetName() const;
    const sead::SafeString& getSoundGroupName() const;
    bool isLooped() const;
    void execOnFianlizeSoundSourceUnifierSource();

    bool isInnerPaused() const;
    void startPrepared();
    bool setReleaseTime(f32 time);
    void setChannelSpeakerType(s32 channel_index, s32 speaker_index, SpeakerChannel speaker);
    bool setStartSamplePos(s32 pos);
    void setIgnorePrefetch(bool ignore);
    bool setStreamRegionCallback(SoundController::StreamRegionCallback callback, void* param);
    bool prepare(bool flag);
    void setInteriorNum(s32 interior_num);
    f32 getTrackVolume(s32 channel_index) const;
    Handle getUnifiedSoundHandle() const;
    s32 getChannelSpeakerType(s32 channel_index, s32 speaker_index) const;
    SpatialCalcResult* getSpatialCalcResult(s32 index) const;
    f32 getCurrentFadeInOutVolume() const;

    bool isActive() const {
        if (mState == State::None)
            return false;
        return mState != State::Stopped;
    }

    State getState() const { return mState; }
    f32 getPlayingTime() const { return mPlayingTime; }

    SpatialSetting& getSpatialSetting() { return mSpatialSetting; }

    SpatialCalculator* getSpatialCalculator() const { return mSpatialCalculator; }
    ISpeakerBalanceSupplier* getSpeakerBalanceSupplier() const { return mSpeakerBalanceSupplier; }

    friend class ActiveSoundLimiter;
    friend class GroupLimiter;
    friend class GroupMgr;
    friend class Handle;
    friend class MarkerController;
    friend class SoundSourceUnifier;
    friend class SpeakerBalanceUnifier;
    friend class Arbiter;
    friend class Emitter;
    friend class RequestSoundLimiter;
    friend class SoundGroup;
    friend class SoundSourceSortFuncs;
    friend class SoundSourceUnifierTarget;

private:
    void beginToPlay_();
    void beginToStop_();
    void calcPlaying_();
    void calcState_();
    void spatialCalcNormal_(bool force);
    bool setupSpatialCalcUnified_(bool* flag);
    void freeSoundSourceUnifier_(f32 fade_out_time);
    void removeFromEmitter_();

    void aggregateAndClampParams_();
    void updateMixBalance_(s32 channel_index, f32 volume);
    void updateMixBalancePositional_(sead::SafeArray<SpeakerChannelVolume, 1>* balance,
                                     s32 channel_index, s32 channel_num);
    void updateMixBalanceUnpositional_(sead::SafeArray<SpeakerChannelVolume, 1>* balance,
                                       s32 channel_index, s32 channel_num);
    void updateBusVolume_();
    void updateBiquadFilter_();

    bool mInitialized;                                              // 0x008
    u8 _09[0x3];                                                    // 0x009
    volatile State mState;                                          // 0x00c (read without caching)
    u32 mId;                                                        // 0x010
    u16 mFlags;                                                     // 0x014
    u8 mPauseFlags;                                                 // 0x016
    u8 mVirtualizedBy;                                              // 0x017
    f32 mPlayingTime;                                               // 0x018
    s32 mPlaySamplePosition;                                        // 0x01c
    s32 mSampleLoopCount;                                           // 0x020
    s32 mStartSamplePos;                                            // 0x024
    f32 mStartDelayTime;                                            // 0x028
    f32 mFadeInTime;                                                // 0x02c
    FadeCurveType mFadeCurveType;                                   // 0x030
    u8 _34[0x4];                                                    // 0x034
    SoundParam mDefaultParam;                                       // 0x038
    SoundParam mParam;                                              // 0x078
    SoundParam* mComputedParam;                                     // 0x0b8
    u8* mComputedParamBuffer;                                       // 0x0c0
    u16 mInteriorNum;                                               // 0x0c8
    u16 mNumChannels;                                               // 0x0ca
    u8 mChannelSpeakerNum[8];                                       // 0x0cc
    f32 mPriority;                                                  // 0x0d4
    f32 mVolumeScale;                                               // 0x0d8
    f32 mPriorityScale;                                             // 0x0dc
    u8 mTrackVolume[8];                                             // 0x0e0
    SoundGroup* mSoundGroup;                                        // 0x0e8
    Emitter* mEmitter;                                              // 0x0f0
    ISpeakerBalanceSupplier* mSpeakerBalanceSupplier;               // 0x0f8
    PlayingStateController* mPlayingStateController;                // 0x100
    SimpleTimedFader* mFadeInFader;                                 // 0x108
    u8 mChannelSpeakerType[8][2];                                   // 0x110
    SpatialSetting mSpatialSetting;                                 // 0x120
    SpatialCalculator* mSpatialCalculator = nullptr;                // 0x1a0
    SpatialPlayingParam* mSpatialPlayingParam = nullptr;            // 0x1a8
    SoundSourceUnifierSource* mSoundSourceUnifierSource = nullptr;  // 0x1b0
    MarkerController* mMarkerController = nullptr;                  // 0x1b8
    sead::ListNode mActiveListNode;                                 // 0x1c0
    sead::ListNode mSoundGroupListNode;                             // 0x1d0
    sead::ListNode mEmitterListNode;                                // 0x1e0
};

KSYS_CHECK_SIZE_NX150(SoundSource, 0x1f0);

}  // namespace aal
