#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <environment/aglEnvObjBuffer.h>
#include <environment/aglEnvObjMgr.h>
#include <environment/aglEnvObjSetMgr.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

namespace gsys {

class ModelSceneConfigList;

class ModelSceneConfig : public sead::hostio::Node, public agl::utl::IParameterObj {
public:
    static constexpr int NumFeatures = 42;
    /// The number of deferred shading models a configuration may declare.
    static constexpr s32 cNumDeferredShadingModels = 8;

    struct FeatureDescription {
        const char* description;
        const char* parameter_name;
        bool is_always_created;
        bool is_always_enabled;
        bool should_create_by_default;
        const char* jp_description;
    };

    enum class Feature {
        LightMap = 0,
        LightProbe = 1,
        SnapShot = 2,
        DepthShadow = 3,
        MaskedLight = 4,
        StaticDepthShadow = 5,
        EnvCubeMap = 6,
        Reflection = 7,
        LocalReflection = 8,
        ZPrePass = 9,
        LightPrePass = 10,
        ShadowPrePass = 11,
        Decal = 12,
        NormalDrawer = 13,
        SSAO = 14,
        SSII = 15,
        SSSSS = 16,
        OcclusionQeuery = 17,
        DeferredShading = 18,
        OpaqueAlphaMask = 19,
        OutlineSilhouette = 20,
        DepthSilhouette = 21,
        XluSeal = 22,
        Cloud = 23,
        VolumeMask = 24,
        XluWater = 25,
        Xlu = 26,
        XluIndirect = 27,
        XluFx = 28,
        ReducedBuffer = 29,
        ShadowMask = 30,
        RadialBlur = 31,
        DOF = 32,
        XluZPrePass = 33,
        Bloom = 34,
        GlareFilter = 35,
        FlareFilter = 36,
        OccludedEffect = 37,
        AutoExposure = 38,
        HDR = 39,
        ColorCorrection = 40,
        FilterAA = 41,
    };

    struct DepthShadowParam {
        agl::utl::Parameter<bool> use_uniform_mtx;
        agl::utl::Parameter<int> cascade_num;
        sead::SafeArray<agl::utl::Parameter<float>, 4> near;
        agl::utl::Parameter<float> far;
        agl::utl::Parameter<float> offset_near;
        agl::utl::Parameter<float> offset_far;
    };

    struct EnvObjSetTemplate : agl::utl::IParameterObj {
        EnvObjSetTemplate();

        agl::utl::Parameter<bool> enable;
        agl::utl::Parameter<int> num;
        agl::utl::Parameter<int> ambient_light_num;
        agl::utl::Parameter<int> directional_light_num;
        agl::utl::Parameter<int> hemisphere_light_num;
        agl::utl::Parameter<int> fog_num;
        agl::utl::Parameter<int> light_map_obj_num;
        agl::utl::Parameter<sead::FixedSafeString<32>> template_name;
    };

    ModelSceneConfig();

    int getStaticDepthShadowDepthFormat() const;
    int getStaticDepthShadowDepthShadowMapFormat() const;

    EnvObjSetTemplate& getEnvObjSetTemplate_(int index) const;

    /// Returns true if the given feature is enabled by this configuration.
    bool isFeatureEnabled(Feature feature) const { return mEnabledFeatures[int(feature)].ref(); }
    /// Returns true if the given feature should be created by this configuration.
    bool shouldCreateFeature(Feature feature) const {
        return mShouldCreateFeatures[int(feature)].ref();
    }
    /// Returns the name of the deferred shading model at the given index.
    const sead::SafeString& getDeferredShadingModelName(s32 index) const {
        return mDeferredShadingModels[index].ref();
    }
    /// Returns true if the Z pre-pass is drawn with the selectable variant.
    bool isZPrePassSelectable() const { return mZPrePassSelectable.ref(); }
    /// Returns true if the GPU stress analyzer is enabled by this configuration.
    bool isGpuStressAnalyzerEnabled() const { return mGpuStressAnalyzerEnable.ref(); }
    /// Returns true if the Hi-Z buffer is expanded for the scene.
    bool isHizExpandEnable() const { return mHizExpandEnable.ref(); }
    /// Use the current depth buffer for bloom after the translucent depth pass.
    bool isBloomCorrectDepth() const { return mBloomCorrectDepth.ref(); }
    /// Returns true if the normalized linear depth buffers are allocated for the scene.
    bool isNldEnable() const { return mNldEnable.ref(); }
    /// Returns true if the G-Buffer depth buffer is allocated for the scene.
    bool isGBufferDepth() const { return mGBufferDepth.ref(); }
    /// Returns true if the reduced normal buffer keeps its own reduce pass.
    bool isGBufferNormalDisableReduce() const { return mGBufferNormalDisableReduce.ref(); }
    /// Returns true if the depth buffers are reduced with the depth reduce variation.
    bool isDepthReduce() const { return mDepthReduce.ref(); }
    /// Returns true if the G-Buffer albedo buffer is stored in sRGB.
    bool isGBufferAlbedoSrgb() const { return mGBufferAlbedoSrgb.ref(); }
    /// Returns true if the G-Buffer normal buffer stores 8 bits per channel.
    bool isGBufferNormal8Bit() const { return mGBufferNormal8Bit.ref(); }
    /// Returns the format the G-Buffer material ID buffer is stored with.
    s32 getGBufferMaterialIdFormat() const { return mGBufferMaterialIdFormat.ref(); }
    /// Returns true if the G-Buffer albedo buffer is reduced with nearest filtering.
    bool isGBufferAlbedoReduceNearest() const { return mGBufferAlbedoReduceNearest.ref(); }
    /// Returns true if the G-Buffer normal buffer is reduced with nearest filtering.
    bool isGBufferNormalReduceNearest() const { return mGBufferNormalReduceNearest.ref(); }
    /// Returns true if the indirect buffer is stored with low dynamic range colours.
    bool isIndirectBufferLDR() const { return mIndirectBufferLDR.ref(); }
    /// Returns true if the full resolution normalized linear depth buffer stores 32 bits per pixel.
    bool isNld32Bit() const { return mNld32Bit.ref(); }
    /// Returns true if the reduced normalized linear depth buffers store 32 bits per pixel.
    bool isNldHalf32Bit() const { return mNldHalf32Bit.ref(); }
    /// Returns true if the reduced buffers store 16 bits per channel.
    bool isReducedBuffer16Bit() const { return mReducedBuffer16Bit.ref(); }
    /// Returns true if the reduced buffers are drawn with the edge adjust variation.
    bool isReducedBufferEdgeAdjust() const { return mReducedBufferEdgeAdjust.ref(); }
    /// Returns the coefficient the edge adjust variation of the reduced buffer pass scales with.
    f32 getReducedBufferEdgeAdjustCoeff() const { return mReducedBufferEdgeAdjustCoeff.ref(); }
    /// Returns true if the anti-alias filter allocates the resource textures of SMAA.
    bool isInitFilterAaSmaaResTextures() const { return mInitFilterAaSmaaResTextures.ref(); }
    /// Returns true if the reduced buffers are drawn with baked edge adjustments.
    bool isReducedBufferEdgeAdjustBake() const { return mReducedBufferEdgeAdjustBake.ref(); }
    /// Returns true if the reduced buffers are drawn with baked bloom adjustments.
    bool isReducedBufferBlurAdjustBake() const { return mReducedBufferBlurAdjustBake.ref(); }
    /// Returns true if the DRC command buffer path also drives the anti-alias filter.
    bool isEnableDrcFilterAa() const { return mEnableDrcFilterAa.ref(); }
    /// Returns true if the light pre-pass textures are half resolution.
    bool isLightPrepassTextureHalf() const { return mLightPrepassTextureHalf.ref(); }
    /// Returns the size the sphere light maps are allocated with.
    s32 getLightMapSizeSphere() const { return mLightMapSizeSphere.ref(); }
    /// Returns the size the cube light maps are allocated with.
    s32 getLightMapCube() const { return mLightMapCube.ref(); }
    /// Returns the maximum number of light maps of the given kind; the kinds are the entries of
    /// mLmMax. See Config::mLmMax.
    s32 getLmMax(s32 index) const { return mLmMax[index].ref(); }
    /// Returns the allocation argument of the environment object buffer of the scene.
    const agl::env::EnvObjBuffer::AllocateArg& getEnvObjBufferAllocateArg() const {
        return mEnvObjBufferAllocateArg;
    }
    /// Returns true if linear lighting is enabled for the scene.
    bool isLinearLightingEnable() const { return mLinearLightingEnable.ref(); }

    /// Returns the width of the static depth shadow texture.
    s32 getStaticSdwWidth() const { return mStaticSdwWidth.ref(); }
    /// Returns the number of extended depth shadow clip planes.
    s32 getDepthShadowExClipPlaneNum() const { return mDepthShadowExClipPlaneNum.ref(); }
    /// Returns true if the depth shadows are only used to check for intersections.
    bool isDepthShadowCheckOnly() const { return mDepthShadowCheckOnly.ref(); }
    /// Returns true if the depth shadow maps keep a hierarchical Z buffer.
    bool isDepthShadowEnableHiZ() const { return mDepthShadowEnableHiZ.ref(); }
    /// Returns the bit mask of the depth shadow clip planes that are enabled.
    s32 getDepthShadowClipPlaneEnable() const { return mDepthShadowClipPlaneEnable.ref(); }
    /// Returns the clip plane of the given index.
    const sead::Vector4f& getDepthShadowClipPlane(s32 index) const {
        return mDepthShadowClipPlanes[index].ref();
    }
    /// Returns the distance below which a depth shadow cascade is used.
    f32 getDepthShadowRefValueThreshold(s32 cascade_index) const {
        return mDepthShadowRefValueThresholds[cascade_index].ref();
    }
    /// Returns the number of projection shadows.
    s32 getProjectionShadowNum() const { return mProjectionShadowNum.ref(); }
    /// Returns the cascade settings of the given depth shadow parameter set.
    const DepthShadowParam& getDepthShadowParam(s32 index) const {
        return mDepthShadowParams[index];
    }
    /// Returns true if the depth shadow maps are forced into array textures.
    bool isDepthShadowForceArray() const { return mDepthShadowForceArray.ref(); }
    /// Returns the near/far margin applied to the cascades of the depth shadows.
    f32 getDepthShadowNearFarMargin() const { return mDepthShadowNearFarMargin.ref(); }

    bool preRead_() override;
    void postRead_() override;
    bool preWrite_() const override;

    static constexpr int cConfig_Max = 32;
    /// The number of depth shadow clip planes the config declares.
    static constexpr s32 cDepthShadowClipPlaneNum = 4;

private:
    friend class ModelSceneConfigList;
    friend class ModelSceneFx;

    agl::utl::IParameterObj mInitOnlyParamObj;
    agl::env::EnvObjMgr::InitArg mEnvObjMgrInitArg;
    agl::env::EnvObjBuffer::AllocateArg mEnvObjBufferAllocateArg;

    sead::SafeArray<agl::utl::Parameter<bool>, NumFeatures> mEnabledFeatures;
    sead::SafeArray<agl::utl::Parameter<bool>, NumFeatures> mShouldCreateFeatures;
    agl::env::EnvObjSetMgr::InitArg mEnvObjSetMgrInitArg;
    const sead::FixedSafeString<32>* mConfigName{};
    ModelSceneConfigList* mpConfigList{};
    bool mIsReadSuppressed = false;
    bool mIsLoaded = false;
    sead::FixedSafeString<64> _17A0;
    int mIndex1 = -1;
    int mIndex2 = -1;
    int mStaticSdwDepthFormat;
    int mStaticSdwShadowMapFormat;
    agl::utl::Parameter<float> mOpaPolygonOffset;
    agl::utl::Parameter<float> mOpaPolygonScale;
    agl::utl::Parameter<float> mXluPolygonOffset;
    agl::utl::Parameter<float> mXluPolygonScale;
    agl::utl::Parameter<float> mRevPolygonOffset;
    agl::utl::Parameter<float> mRevPolygonScale;
    agl::utl::Parameter<bool> mLinearLightingEnable;
    agl::utl::Parameter<bool> mHizExpandEnable;
    agl::utl::Parameter<bool> mNldEnable;
    agl::utl::Parameter<bool> mNld32Bit;
    agl::utl::Parameter<bool> mNldHalf32Bit;
    agl::utl::Parameter<bool> mDepthReduce;
    agl::utl::Parameter<bool> mZPrePassSelectable;
    agl::utl::Parameter<bool> mDepthClear;
    agl::utl::Parameter<bool> mGBufferAlbedoSrgb;
    agl::utl::Parameter<bool> mIndirectBufferLDR;
    agl::utl::Parameter<bool> mReducedBuffer16Bit;
    agl::utl::Parameter<bool> mReducedBufferEdgeAdjustBake;
#ifdef UKING_NX_V150
    agl::utl::Parameter<bool> mReducedBufferBlurAdjustBake;
#endif
    agl::utl::Parameter<bool> mReducedBufferEdgeAdjust;
    agl::utl::Parameter<float> mReducedBufferEdgeAdjustCoeff;
    agl::utl::Parameter<bool> mGBufferAlbedoReduceNearest;
    agl::utl::Parameter<bool> mGBufferNormal8Bit;
    agl::utl::Parameter<bool> mGBufferNormalDisableReduce;
    agl::utl::Parameter<bool> mGBufferNormalReduceNearest;
    agl::utl::Parameter<bool> mGBufferNormalZSignW;
    agl::utl::Parameter<bool> mGBufferDepth;
    agl::utl::Parameter<int> mGBufferMaterialIdFormat;
    agl::utl::Parameter<int> mBaseResoWidth;
    agl::utl::Parameter<int> mBaseResoHeight;
    agl::utl::Parameter<bool> mGpuStressAnalyzerEnable;
    agl::utl::Parameter<bool> mEnableDrcFilterAa;
    agl::utl::Parameter<bool> mInitFilterAaSmaaResTextures;
    agl::utl::Parameter<bool> mGpuStressAnalyzerReduceBufferenable;
    sead::SafeArray<agl::utl::Parameter<int>, 3> mLmMax;
    agl::utl::Parameter<int> mLightMapSizeSphere;
    agl::utl::Parameter<int> mLightMapCube;
    agl::utl::Parameter<int> mLightMapAmbientLight;
    agl::utl::Parameter<int> mLightMapHemiSphereLight;
    agl::utl::Parameter<int> mLightMapDirectionalLight;
    sead::SafeArray<agl::utl::Parameter<int>, 2> mCubeMapMaxTex;
    agl::utl::Parameter<bool> mLightPrepassTextureHalf;
    agl::utl::Parameter<bool> mUseDecalAo;
    agl::utl::Parameter<int> mDecalAoObjectMax;
    agl::utl::Parameter<int> mDecalAoTextureMax;
    agl::utl::Parameter<int> mDecalAoTextureWidth;
    agl::utl::Parameter<int> mDecalAoTextureHeight;
    agl::utl::Parameter<int> mDecalAoTextureCannelNum;
    agl::utl::Parameter<bool> mUseDecalBuffer;
    agl::utl::Parameter<bool> mUseDecalTrail;
    agl::utl::Parameter<int> mStaticSdwWidth;
    mutable agl::utl::Parameter<sead::FixedSafeString<32>> mStaticSdwDepthFormatName;
    mutable agl::utl::Parameter<sead::FixedSafeString<32>> mStaticSdwShadowMapFormatName;
    agl::utl::Parameter<bool> mMaskedLightShadowOnly;
    agl::utl::Parameter<int> mDepthShadowClipPlaneEnable;
    agl::utl::Parameter<int> mDepthShadowExClipPlaneNum;
    sead::SafeArray<agl::utl::Parameter<sead::Vector4f>, cDepthShadowClipPlaneNum>
        mDepthShadowClipPlanes;
    agl::utl::Parameter<float> mDepthShadowPcfOffset;
    agl::utl::Parameter<int> mDepthShadowTexWidth;
    agl::utl::Parameter<int> mDepthShadowTexHeight;
    agl::utl::Parameter<bool> mDepthShadowEnableBbClip;
    agl::utl::Parameter<bool> mDepthShadowCheckOnly;
    agl::utl::Parameter<bool> mDepthShadowMatrixViewCoordinate;
    agl::utl::Parameter<bool> mDepthShadowEnableHiZ;
    agl::utl::Parameter<bool> mDepthShadowForceArray;
    agl::utl::Parameter<bool> mBloomCorrectDepth;
    agl::utl::Parameter<float> mDepthShadowNearFarMargin;
    agl::utl::Parameter<float> mDepthShadowPolygonOffset;
    agl::utl::Parameter<float> mDepthShadowPolygonScale;
    sead::SafeArray<agl::utl::Parameter<float>, 4> mDepthShadowRefValueThresholds;
    agl::utl::Parameter<bool> mDepthShadowReleaseGbuffer;
    sead::SafeArray<DepthShadowParam, 2> mDepthShadowParams;
    agl::utl::Parameter<int> mProjectionShadowNum;
    agl::utl::Parameter<bool> mProjShadowMatrixViewCoordinate;
    agl::utl::Parameter<float> mSsaoWidthScale;
    agl::utl::Parameter<bool> mSsaoIsDepthFull;
    agl::utl::Parameter<int> mModelSceneEnvDataSetNum;
    agl::utl::Parameter<bool> mCubemapArray;
    agl::utl::Parameter<float> mCubemapDynamicRange;
    agl::utl::Parameter<float> mCubemapHdrComposePower;
    agl::utl::Parameter<u32> mCubemapMaxModelUnitNum;
    agl::utl::Parameter<u32> mCubemapMaxShapeNum;
    agl::utl::Parameter<bool> mCubemapDisableEncode;
    agl::utl::Parameter<int> mModelNum;
    agl::utl::Parameter<int> mModelUnitNum;
    agl::utl::Parameter<int> mShapeNum;
    agl::utl::Parameter<int> mOcclusionQueryNum;
    agl::utl::Parameter<int> mEnvObjPointLightNum;
    agl::utl::Parameter<int> mEnvObjPointLightRigNum;
    agl::utl::Parameter<int> mEnvObjSpotLightNum;
    agl::utl::Parameter<int> mEnvObjSpotLightRigNum;
    agl::utl::Parameter<int> mEnvObjMaskedSpotLightNum;
    agl::utl::Parameter<int> mEnvObjMaskedSpotLightRigNum;
    agl::utl::Parameter<int> mEnvObjMaskedProjLightNum;
    agl::utl::Parameter<int> mOfxNumLensFlare;
    agl::utl::Parameter<int> mOfxNumLensFlarePreset;
    agl::utl::Parameter<int> mOfxNumLensFlareDynamic;
    agl::utl::Parameter<int> mOfxNumLensFlareDynamicPreset;
    agl::utl::Parameter<int> mOfxNumLensFlareRig;
    agl::utl::Parameter<int> mOfxNumLensFlareRigObj;
    agl::utl::Parameter<int> mOfxNumLensFlareRigPreset;
    agl::utl::Parameter<int> mOfxNumLargeLensFlareRig;
    agl::utl::Parameter<int> mOfxNumLargeLensFlareRigObj;
    agl::utl::Parameter<int> mOfxNumLargeLensFlareRigPreset;
    sead::SafeArray<agl::utl::Parameter<sead::FixedSafeString<64>>, cNumDeferredShadingModels>
        mDeferredShadingModels;
    agl::utl::Parameter<sead::FixedSafeString<64>> mSceneMaterialModel;
    sead::SafeArray<agl::utl::Parameter<sead::FixedSafeString<32>>, 8> mUserVisualizeClrNames;
    sead::SafeArray<agl::utl::Parameter<sead::FixedSafeString<32>>, 8> mUserVisualizeTexNames;
};

class ModelSceneConfigList : public sead::hostio::Node, public agl::utl::IParameterIO {
public:
    struct EnvObjSetTemplateList : agl::utl::IParameterList {
        EnvObjSetTemplateList();
        bool preRead_() override;

        bool mIsApplySkipped = false;
    };

    ModelSceneConfigList();

    // sic
    void applyResouce(const void* resource);

    const ModelSceneConfig& setup(const sead::SafeString& config_name);
    void reload(const sead::SafeString& config_name);

    void copyPassConfig(const sead::SafeString& config_name_1,
                        const sead::SafeString& config_name_2);

    void copyPassConfig(int config_idx_1, int config_idx_2);

protected:
    bool preRead_() override;
    void postRead_() override;
    bool preWrite_() const override;

private:
    friend class ModelSceneConfig;

    ModelSceneConfig& addNewConfig_(const sead::SafeString& config_name);
    void deleteConfig_(ModelSceneConfig* config);

    agl::utl::IParameterObj mNameArrayObj;
    EnvObjSetTemplateList mEnvObjSetTemplateList;
    sead::SafeArray<ModelSceneConfig, ModelSceneConfig::cConfig_Max> mConfigs;
    sead::SafeArray<agl::utl::Parameter<sead::FixedSafeString<32>>, ModelSceneConfig::cConfig_Max>
        mConfigNames;
    sead::SafeArray<ModelSceneConfig::EnvObjSetTemplate, 8> mEnvObjSetTemplates;
    int mCurrentConfigIndex = -1;
    bool mIsTopLevelApply = true;
    const void* mResource = nullptr;
};

}  // namespace gsys
