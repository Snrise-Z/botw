#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterObj.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::world {

// TODO
class SkyMgr : public Job {
    SEAD_RTTI_OVERRIDE(SkyMgr, Job)
public:
    struct PrCloud {
        agl::utl::Parameter<float> mScrollSpd;
        agl::utl::Parameter<float> mNoiseAdd1;
        agl::utl::Parameter<float> mNoiseAdd2;
        agl::utl::Parameter<float> mNoiseAdd1_side;
        agl::utl::Parameter<float> mNoiseAdd2_side;
        agl::utl::Parameter<float> mPosDensityChgRange;
        agl::utl::Parameter<float> mPosDensityChgPower;
        agl::utl::Parameter<float> mPosDensityChgSpeed;
        /// Normalised progress (0..1) of the position density change animation.
        float mPosDensityChgProgress;
        /// State of the position density change animation (0 = randomise, 1 = fade in, 2 = fade
        /// out).
        u8 mPosDensityChgState;
        agl::utl::Parameter<float> mWindVecAdd;
        /// Per-cloud random phase added to the wind direction.
        float mWindAngleSeed;
        u32 _12c;
        agl::utl::Parameter<int> mBaseTextureNo;
        agl::utl::Parameter<int> mNoiseTextureNo;
        agl::utl::Parameter<bool> mbCloudTexBlend;
        agl::utl::Parameter<float> mCloudTexBlendRate;
        agl::utl::Parameter<int> mBaseTextureNo_Blend;
        agl::utl::Parameter<int> mNoiseTextureNo_Blend;
        agl::utl::ParameterObj mObj;
    };
    KSYS_CHECK_SIZE_NX150(PrCloud, 0x220);

    struct PrCloudV {
        agl::utl::Parameter<float> mDistotion;
        agl::utl::Parameter<float> mDensity;
        agl::utl::Parameter<float> mAlphaMul;
        agl::utl::Parameter<float> mAlphaThreshold;
        agl::utl::Parameter<float> mBaseTexScale;
        agl::utl::Parameter<float> mEmbossWidth;
        agl::utl::Parameter<float> mEmbossDensity;
        agl::utl::Parameter<float> mShadowPower;
        agl::utl::Parameter<float> mHighlightPower;
        agl::utl::Parameter<float> mHighlightRange;
        agl::utl::Parameter<float> mHighlightAmbient;
        agl::utl::Parameter<float> mSkyHeight;
        agl::utl::Parameter<float> mDensityMax;
        agl::utl::Parameter<float> mDensityMin;
        agl::utl::Parameter<float> mDensitySinSeedAdd;
        /// Accumulated phase of the density oscillation.
        float mDensitySinSeed;
        /// Whether to use the fixed mDensity value instead of the oscillating one.
        bool mbDensityFixed;
        agl::utl::Parameter<float> mAlphaMulMax;
        agl::utl::Parameter<float> mAlphaMulMin;
        agl::utl::Parameter<float> mAlphaMulSinSeedAdd;
        /// Accumulated phase of the alpha multiplier oscillation.
        float mAlphaMulSinSeed;
        /// Whether to use the fixed mAlphaMul value instead of the oscillating one.
        bool mbAlphaMulFixed;
        agl::utl::Parameter<float> mDistotionMax;
        agl::utl::Parameter<float> mDistotionMin;
        agl::utl::Parameter<float> mDistotionSinSeedAdd;
        /// Accumulated phase of the distortion oscillation.
        float mDistotionSinSeed;
        /// Whether to use the fixed mDistotion value instead of the oscillating one.
        bool mbDistotionFixed;
        agl::utl::Parameter<float> mAlphaThresholdMax;
        agl::utl::Parameter<float> mAlphaThresholdMin;
        agl::utl::Parameter<float> mAlphaThresholdSinSeedAdd;
        /// Accumulated phase of the alpha threshold oscillation.
        float mAlphaThresholdSinSeed;
        /// Whether to use the fixed mAlphaThreshold value instead of the oscillating one.
        bool mbAlphaThresholdFixed;
        agl::utl::Parameter<float> mSkyHeightMax;
        agl::utl::Parameter<float> mSkyHeightMin;
        agl::utl::Parameter<float> mSkyHeightSinSeedAdd;
        /// Accumulated phase of the sky height oscillation.
        float mSkyHeightSinSeed;
        /// Whether to use the fixed mSkyHeight value instead of the oscillating one.
        bool mbSkyHeightFixed;
        agl::utl::Parameter<float> mBaseTexScaleMax;
        agl::utl::Parameter<float> mBaseTexScaleMin;
        agl::utl::Parameter<float> mBaseTexScaleSinSeedAdd;
        /// Accumulated phase of the base texture scale oscillation.
        float mBaseTexScaleSinSeed;
        /// Whether to use the fixed mBaseTexScale value instead of the oscillating one.
        bool mbBaseTexScaleFixed;
        agl::utl::Parameter<float> mBacklightPowe;
        agl::utl::Parameter<float> mBacklightRange;
        agl::utl::Parameter<float> mBacklightParam0;
        agl::utl::Parameter<float> mBacklightParam1;
        agl::utl::Parameter<float> mDarkSideNoiseParam;
        agl::utl::Parameter<float> mLightSideNoiseParam;
        agl::utl::ParameterObj mObj;
    };
    KSYS_CHECK_SIZE_NX150(PrCloudV, 0x4e0);

    struct SkyPalette {
        agl::utl::Parameter<float> mPosDensityChgPower;
        agl::utl::Parameter<float> mHeight;
        agl::utl::Parameter<float> mDistotion;
        agl::utl::Parameter<float> mDensity;
        agl::utl::Parameter<float> mAlphaMul;
        agl::utl::Parameter<float> mAlphaThreshold;
        agl::utl::Parameter<float> mBaseTexScale;
        agl::utl::Parameter<float> mSkyTexBlendRatio;
        agl::utl::ParameterObj mObj;
    };
    KSYS_CHECK_SIZE_NX150(SkyPalette, 0x130);

    static constexpr int NumSkyPalettes = 8;

    struct CloudPat {
        agl::utl::Parameter<float> mHeight;
        agl::utl::Parameter<float> mDistotion;
        agl::utl::Parameter<float> mDensity;
        agl::utl::Parameter<float> mAlphaMul;
        agl::utl::Parameter<float> mAlphaThreshold;
        agl::utl::Parameter<float> mTexBlendRatio;
        agl::utl::ParameterObj mObj;
    };
    KSYS_CHECK_SIZE_NX150(CloudPat, 0xf0);

    static constexpr int NumCloudPats = 3;

    struct CloudSpd {
        agl::utl::Parameter<float> mCloudPatNoisePow;
        agl::utl::Parameter<float> mCloudPatWindPow;
        agl::utl::ParameterObj mObj;
    };
    KSYS_CHECK_SIZE_NX150(CloudSpd, 0x70);

    SkyMgr();
    ~SkyMgr() override;

    void init_(sead::Heap* heap) override;
    void calcType2_() override;
    JobType getType() const override { return JobType::Sky; }

    void reset();
    void onTimeUpdate();
    /// Sends the current sun direction to the graphics system.
    void applySunDirection();

    void setCloudShadowPos(sead::Vector2f pos);
    void setCloudShadowMove(sead::Vector2f move);

    int getCloudShadowOnOff() const { return mCloudShadowOnOff; }
    void setCloudShadowOnOff(int value) { mCloudShadowOnOff = value; }

    /// Returns the direction the moon light comes from.
    const sead::Vector3f& getMoonDir() const { return mSkyLight.mMoonDir; }
    /// Returns the axis around which the moon orbits.
    const sead::Vector3f& getMoonOrbitAxis() const { return mMoonOrbitAxis; }
    /// Returns the distance by which the sun/moon is displaced from the camera.
    f32 getSunMoonDispDist() const { return mSunMoonDispDist.ref(); }
    /// Returns the scale applied to the sun actor.
    f32 getSunScale() const { return mSunScale.ref(); }

    /// Returns the blend weight applied to the oscillating sky/cloud parameters.
    f32 getSkyAnimWeight() const { return mSkyAnimWeight; }

    void setSkyPaletteType(int type) {
        mSkyPaletteTypeTimer = 2;
        mSkyPaletteType = type;
    }

private:
    friend class Manager;

    /// Moon and sun light directions/colors used by the sky rendering.
    struct SkyLight {
        sead::Vector3f mMoonDir;
        sead::Vector3f mSunDir;
        sead::Vector3f mMoonColor;
        sead::Vector3f mSunColor;
        sead::Vector3f _30;
        sead::Vector3f _3c;
    };
    SkyLight mSkyLight;
    u16 _68;
    sead::SafeArray<PrCloud, 3> mPrCloud;
    sead::SafeArray<sead::SafeArray<PrCloudV, 2>, 3> mPrCloudV;
    sead::SafeArray<SkyPalette, NumSkyPalettes> mSkyPalette0;
    sead::SafeArray<SkyPalette, NumSkyPalettes> mSkyPalette2;
    sead::SafeArray<CloudPat, NumCloudPats> mCloudPat0;
    sead::SafeArray<CloudPat, NumCloudPats> mCloudPat2;
    sead::SafeArray<CloudSpd, NumCloudPats> mCloudSpd;
    u8 _3e00[8];
    agl::utl::Parameter<float> mSunSlope;
    agl::utl::Parameter<float> mSunMoonDispDist;
    agl::utl::Parameter<float> mSunScale;
    agl::utl::Parameter<float> mMoonScale;
    agl::utl::Parameter<float> mSunDirYStop;
    agl::utl::ParameterObj mSunParamObj;
    sead::Vector3f _3ed8;
    sead::Vector3f _3ee4;
    // The light uses a clamped elevation (or lightning); the sky retains the orbital vector.
    sead::Vector3f mDirectionalLightVector;
    sead::Vector3f mCelestialBodyVector;
    sead::Vector3f mSunDir;
    sead::Vector3f mMoonOrbitAxis;
    // 0x3f20: cloud shadow position
    sead::Vector2f mCloudShadowPos;
    // 0x3f28: cloud shadow movement
    sead::Vector2f mCloudShadowMove;
    float mLightTransitionFade;
    float mLightTransitionFadeTarget;
    float mLightTransitionFadeRate;
    /// Blend weight applied to the oscillating sky/cloud parameter values.
    float mSkyAnimWeight;
    float mMoonAnimWeight;
    /// Progress (0..1) of the sun rotation over the sunrise period.
    float mSunriseProgress;
    float mSunriseProgressTarget;
    float mSunriseProgressRate;
    float _3f50;
    float _3f54;
    float _3f58;
    float _3f5c;
    int _3f60;
    int _3f64;
    float _3f68;
    float _3f6c;
    float _3f70;
    float _3f74;
    float _3f78;
    float _3f7c;
    float _3f80;
    float _3f84;
    float _3f88;
    float _3f8c;
    float _3f90;
    float _3f94;
    float _3f98;
    /// Whether the cloud shadow should be rendered.
    int mCloudShadowOnOff;  // 0x3f9c
    // 0x3fa0
    int mCloudShadowMoveTimer;
    int mSkyPaletteType;       // 0x3fa4
    int mSkyPaletteTypeTimer;  // 0x3fa8
    bool mUseMoonLight;

public:
    /// Countdown that keeps the cloud shadow disabled; written by the weather tag AI.
    u8 mCloudShadowOffTimer;  // 0x3fad

private:
    bool _3fae;
    bool _3faf;
    bool _3fb0;
    bool _3fb1;
};
KSYS_CHECK_SIZE_NX150(SkyMgr, 0x3fb8);

}  // namespace ksys::world
