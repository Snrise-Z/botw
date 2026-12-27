#pragma once

#include <math/seadVector.h>
#include "aal/SimpleTimedFader.h"
#include "xlink2/xlink2HandleSLink.h"

namespace ksys::snd {

/// Borrowed from EnvSePointMgr. Only the prefix used by the rain channels is modeled;
/// do not construct or delete the controller here.
class RainEnvSound {
    RainEnvSound();
    virtual ~RainEnvSound();
    RainEnvSound(const RainEnvSound&) = delete;
    RainEnvSound& operator=(const RainEnvSound&) = delete;

public:
    void reset();
    void stop();

private:
    void fade(s32 fade_time);
    f32 calcShelter(const sead::Vector3f& position) const;
    void updateChannels(xlink2::UserInstanceSLink* user, f32 pitch, f32 filter);

    struct Channel {
        const char* mAssetKey;
        f32 mMinIntensity;
        f32 mMaxIntensity;
    };
    static constexpr s32 NumChannels = 3;
    struct DefaultParam {
        f32 mShelterLerp;
        f32 mMaxHeight;
        s32 mHeightDelayFrames;
        f32 mAirborneHeightLerp;
        f32 mGroundedHeightLerp;
        f32 mMinHeight;
        f32 mShelterFilterScale;
        f32 mHeightFilterScale;
        f32 mHeightPitchScale;
        f32 mBiquadScale;
        f32 mBlueSkyRainFadeTime;
        f32 mFreezingFadeTime;
        Channel mChannels[NumChannels];
    };
    static DefaultParam sDefaultParam;

    xlink2::HandleSLink mChannelHandles[NumChannels];
    f32 mShelter;
    bool mHasShelterSample;
    f32 mSmoothedHeight;
    s32 mHeightDelayFrames;
    f32 mRainIntensity;
    aal::SimpleTimedFader mBlueSkyRainFade;
    aal::SimpleTimedFader mFreezingFade;
    bool mBlueSkyRain;
    bool mBelowFreezing;
    f32 mPlayerHeightAboveGround;
};

}  // namespace ksys::snd
