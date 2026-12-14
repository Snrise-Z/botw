#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"
#include "aal/VirtualizeMode.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class AssetInfo;
class SoundController;

/// Drives the play state of a single sound source: starting, releasing, pausing and virtualising
/// the sound it controls. A virtualised sound is released to the arbiter, but its playing position
/// keeps being tracked so that it can be resumed where it would have been.
class PlayingStateController {
public:
    enum class State : s32 {
        None = 0,
        Playing = 1,
        Releasing = 2,
        Virtualized = 3,
        Unvirtualized = 4,
    };

    PlayingStateController();
    virtual ~PlayingStateController();

    void initialize(sead::Heap* heap);
    void finalize();
    void reset();

    void setReleaseTime(f32 time);
    void setVirtualizeMode(VirtualizeMode mode);

    bool start(bool flag);
    void stopWithRelease();
    void stopForce();

    void preCalc();
    void calc();

    bool virtualize();
    void unvirtualize();
    void pause(bool paused, f32 fade_time);

    s32 getPlayingSamplePos() const;
    bool execOnDestroyWaveAsset(u64 assetId, u64 waveId, bool unknown1, bool unknown2);

private:
    friend class SoundSource;

    bool restart_(u32 start_sample_offset, f32 fade_time);
    void updateVirtualPlayingPos_();

    SoundController* mSoundController;  // 0x08
    State mState;                       // 0x10
    VirtualizeMode mVirtualizeMode;     // 0x14
    bool mIsPaused;                     // 0x18
    u8 _19[0x3];                        // 0x19
    f32 mReleaseTime;                   // 0x1c
    f32 mRestartFadeTime;               // 0x20
    f32 mVirtualPlayingPos;             // 0x24
    sead::CriticalSection mCS;          // 0x28
};

KSYS_CHECK_SIZE_NX150(PlayingStateController, 0x68);

}  // namespace aal
