#pragma once

#include <basis/seadTypes.h>
#include <xlink2/xlink2ResourceAccessorSLink.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace nn {
namespace atk {
class SoundHandle;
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

    State getState() const { return mState; }
    AssetInfo* getAssetInfo() const { return mAssetInfo; }

private:
    State mState;                        // 0x08
    FadeCurveType mFadeCurveType;        // 0x0c
    u32 mStartSampleOffset;              // 0x10
    u8 _14[0x4];                         // 0x14
    u8 _18[0x10];                        // 0x18
    f32 mVolume;                         // 0x28
    u32 mPriority;                       // 0x2c
    AssetInfo* mAssetInfo;               // 0x30
    SimpleTimedFader* mFader;            // 0x38
    nn::atk::SoundHandle* mSoundHandle;  // 0x40
};

KSYS_CHECK_SIZE_NX150(SoundController, 0x48);

}  // namespace aal
