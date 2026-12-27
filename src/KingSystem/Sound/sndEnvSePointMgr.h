#pragma once

#include <basis/seadTypes.h>
#include <limits>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldDefines.h"
#include "aal/TimedFader.h"

namespace aal {
class Group;
}

namespace xlink2 {
class UserInstanceSLink;
}

namespace ksys::snd {

class BaseNoiseEnvSound;
class BirdChirpSoundPool;
class BoxWaterSound;
class EnvSeEmitPointList;
class GrudgeBaseSound;
class InsectSoundUserPool;
class RainEnvSound;
class ResourceList;
class WaterObjSound;
class WindEnvSound;

/// Manages the environment sound points used by the EnvSeEmitPoint actors.
class EnvSePointMgr {
public:
    virtual ~EnvSePointMgr() = default;

    void finalize();
    WaterObjSound* getWaterObjSound() const;

private:
    void updateWeatherFade(bool immediate);
    void updatePlayerHeightAboveGround();
    void updateBattleEnvDucking();

    // 0x08 .. 0x20
    u8 _8[0x18]{};

public:
    // 0x20: the lists of emit points that are currently playing a sound.
    EnvSeEmitPointList* mEmitPointList{};

    WaterObjSound* mWaterObjSound{};
    BoxWaterSound* mBoxWaterSound{};
    WindEnvSound* mWindSound{};
    BaseNoiseEnvSound* mBaseNoise{};
    GrudgeBaseSound* mGrudgeSound{};
    RainEnvSound* mRainSound{};
    BirdChirpSoundPool* mBirdChirps{};
    InsectSoundUserPool* mInsectSounds{};
    xlink2::UserInstanceSLink* mEnvUser{};
    bool mCreateEnvActors{};
    s32 mEnvType{};
    const char* mEnvUserName{};
    ResourceList* mEnvResources{};
    s32 mResourceLoadState{};
    f32 mDuckStartTimer{};
    f32 mDuckReleaseTimer{};
    aal::Group* mOutdoorLifeGroup{};

    /// A ducker has brought EnvOutdoorLife all the way down to zero.
    bool mOutdoorLifeDucked{};
    f32 mForestDensity{};
    s32 mForestCellX = std::numeric_limits<s32>::min();
    s32 mForestCellZ = std::numeric_limits<s32>::min();
    aal::TimedFader mForestDensityFade{1.0f, aal::FadeCurveType::Linear, 1.0f};
    aal::TimedFader mWeatherFade{1.0f, aal::FadeCurveType::Linear, 1.0f};
    world::WeatherType mLastPrecipitation = world::WeatherType::Rain;
    bool mIndoors{};
    aal::TimedFader mIndoorFade{1.0f, aal::FadeCurveType::Linear, 1.0f};
    f32 mPlayerHeightAboveGround{};
    u32 mThunderAngleIdx{};
    aal::Group* mThunderGroup{};

    // 0x140: overrides the time of day when >= 0 (e.g. noon for AocField).
    f32 mTimeOverride = -1.0f;

private:
    // 0x144 .. 0x160
    u8 _144[0x1c]{};
};
KSYS_CHECK_SIZE_NX150(EnvSePointMgr, 0x160);
static_assert(offsetof(EnvSePointMgr, mOutdoorLifeDucked) == 0xa0);
static_assert(offsetof(EnvSePointMgr, mWeatherFade) == 0xd8);
static_assert(offsetof(EnvSePointMgr, mLastPrecipitation) == 0x100);
static_assert(offsetof(EnvSePointMgr, mTimeOverride) == 0x140);

}  // namespace ksys::snd
