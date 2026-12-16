#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <xlink2/xlink2ResourceAccessorSLink.h>

#include "KingSystem/Utils/Types.h"

#include "aal/BusType.h"
#include "aal/DeviceType.h"
#include "aal/SpeakerChannelVolume.h"

#include <nn/atk/SoundStartable.h>

namespace sead {
class Heap;
}  // namespace sead

namespace nn {
namespace atk {
class SoundArchivePlayer;
class SoundHandle;
class SoundStartable;
class StreamRegionCallbackParam;
enum class StreamRegionCallbackResult : s32;
}  // namespace atk
}  // namespace nn

namespace aal {

class AssetInfo;
class SimpleTimedFader;

/// Owns the ATK sound handle and the fade/volume state of one sound source.
class SoundController {
public:
    enum class State : s32 {
        None = 0,
        Playing = 1,
        Paused = 2,
        Releasing = 3,
    };

    using StreamRegionCallback =
        nn::atk::StreamRegionCallbackResult (*)(nn::atk::StreamRegionCallbackParam*, void*);

    SoundController();
    virtual ~SoundController();

    static void initPlayer();
    void initialize(sead::Heap* heap);
    void finalize();
    void reset();
    bool start(f32 fade_time, bool flag);
    void release(f32 fade_time);
    void pause(bool paused, f32 fade_time);
    void calc();
    s32 getPlayingSamplePos() const;
    void setStartSampleOffset(u32 offset);
    void setChannelPriority(f32 priority);
    void setPitch(f32 pitch);
    void setLpf(f32 lpf);
    s32 setAssetInfo(const AssetInfo& info);
    void setFadeCurveType(FadeCurveType curve_type);
    void setIgnorePrefetch(bool ignore);
    void setBusVolume(BusType bus_type, f32 volume);
    void setBiquadFilter(s32 type, f32 value);
    void startPrepared();
    __attribute__((disable_tail_calls)) bool isInnerPaused() const;
    u32 setOutputLine(const sead::SafeArray<SpeakerChannelVolume, 1>* balance, s32 channel_num);
    bool checkDeviceEnabledOnOutputLine(DeviceType device, u32 output_line);
    void setSpeakerBalance(const SpeakerChannelVolume& balance, DeviceType device, s32 index,
                           BusType bus_type, u32 flags, f32 volume);
    void setStreamRegionCallback(StreamRegionCallback callback, void* param);

    State getState() const { return mState; }
    AssetInfo* getAssetInfo() const { return mAssetInfo; }

private:
    bool startWaveSound_(nn::atk::SoundStartable::StartInfo* info) const;
    bool startStreamSound_(nn::atk::SoundStartable::StartInfo* info, bool flag) const;

    static bool sChannelPriorityEnabled;
    static bool sUseAmplitudePeak;
    static nn::atk::SoundStartable* sSoundArchivePlayer;

    State mState;                                // 0x08
    FadeCurveType mFadeCurveType;                // 0x0c
    u32 mStartSampleOffset;                      // 0x10
    StreamRegionCallback mStreamRegionCallback;  // 0x18
    void* mStreamRegionCallbackParam;            // 0x20
    f32 mVolume;                                 // 0x28
    s32 mChannelPriority;                        // 0x2c
    AssetInfo* mAssetInfo;                       // 0x30
    SimpleTimedFader* mFader;                    // 0x38
    nn::atk::SoundHandle* mSoundHandle;          // 0x40
};

KSYS_CHECK_SIZE_NX150(SoundController, 0x48);

}  // namespace aal
