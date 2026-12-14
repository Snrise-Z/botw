#include <gsys/gsysModelSceneShadow.h>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysModelSceneConfig.h>
#include <gsys/gsysModelSceneEnv.h>
#include <gsys/gsysORUtil.h>

namespace gsys {

f32 ModelSceneShadow::ProjectionShadowInfo::getDensity(s32 type) const {
    const agl::utl::Parameter<float>* projection;
    if (type == 1 && mUseDensityDrc.ref())
        projection = &mDensityDrc;
    else
        projection = &mDensity;

    const f32 density = sead::Mathf::clamp(projection->ref(), 0.0f, 1.0f);

    f32 scale;
    if (type == 1)
        scale = mProjectionDensityScale;
    else
        scale = mNormalDensityScale;

    return density * sead::Mathf::clamp(scale, 0.0f, 1.0f);
}

// NON_MATCHING: the register allocation and instruction scheduling differ, and the two identity
// matrix members of ProjectionShadowInfo are copied through library calls instead of inline copies.
// The logic is identical (3144 vs 3160 bytes).
void ModelSceneShadow::initialize(int cascade_num, agl::env::EnvObjMgr* env_obj_mgr,
                                  const ModelSceneEnv* env, sead::Heap* heap, sead::Heap* heap2) {
    mEnvObjMgr = env_obj_mgr;
    mEnv = env;

    const s32 cascade_param_num = sModelSceneShadowCascadeParamNum;
    if (cascade_param_num > 0) {
        CascadeParam* params = new (heap, 8, std::nothrow) CascadeParam[cascade_param_num];
        if (params != nullptr) {
            mCascadeParamNum = cascade_param_num;
            mCascadeParams = params;
        }
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::DepthShadow)) {
        mDepthShadowInfo.initialize(cascade_num, mConfig, this,
                                    &ModelSceneShadow::depthShadowCallback_, heap);
        this->addObj(&mDepthShadowInfo,
                     sead::FormatFixedSafeString<32>("depth_shadow_parameter_%d", 0));

        if (cascade_num >= 1) {
            for (u32 i = 0; i < static_cast<u32>(cascade_num); ++i) {
                mDepthShadowCascadeMask |= 1u << i;
                agl::sdw::DepthShadow* shadow = (i < mDepthShadowInfo.getCascadeNum()) ?
                                                    &mDepthShadowInfo.getDepthShadows()[i] :
                                                    mDepthShadowInfo.getDepthShadows();
                shadow->mBoundingCalcType = mConfig->isDepthShadowCheckOnly() ? 2 : 1;
            }
        }

        const s32 clip_plane_num = mConfig->getDepthShadowExClipPlaneNum();
        if (clip_plane_num > 0) {
            ClipPlane* clip_planes = new (heap, 8, std::nothrow) ClipPlane[clip_plane_num];
            if (clip_planes != nullptr) {
                mClipPlaneNum = clip_plane_num;
                mClipPlanes = clip_planes;
            }
        }
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::StaticDepthShadow)) {
        this->addObj(&mStaticDepthShadow.mParamObj, "static_depth_shadow_parameter");
        mStaticDepthShadow.mLightName.init(sead::SafeString::cEmptyString, "light_name",
                                           "light_name", &mStaticDepthShadow.mParamObj);

        agl::sdw::StaticDepthShadow::CreateArg arg;
        arg.mWidth = mConfig->getStaticSdwWidth();
        arg.mDepthFormat = mConfig->getStaticDepthShadowDepthFormat();
        arg.mShadowMapFormat = mConfig->getStaticDepthShadowDepthShadowMapFormat();
        mStaticDepthShadow.initialize(arg, heap);

        mFlags |= 1;
        mStaticDepthShadowTexturePage.setUp(1, sead::SafeString("gsysStaticDepthShadow"), heap);
    }

    const s32 projection_shadow_num = mConfig->getProjectionShadowNum();
    if (projection_shadow_num > 0) {
        ProjectionShadowInfo* shadows =
            new (heap, 8, std::nothrow) ProjectionShadowInfo[projection_shadow_num];
        if (shadows != nullptr) {
            mProjectionShadowNum = projection_shadow_num;
            mProjectionShadows = shadows;
        }
    }

    if (mProjectionShadowNum != 0) {
        for (u32 i = 0; i < static_cast<u32>(mProjectionShadowNum); ++i) {
            ProjectionShadowInfo& info = mProjectionShadows[i];
            sead::FormatFixedSafeString<32> name("projection_shadow_%d", i);
            info.mParamIO.removeObj(&info.mParamObj);
            this->addObj(&info.mParamObj, name);
            info.mProjName.init(sead::SafeString::cEmptyString, "proj_name", "proj_name",
                                &info.mParamObj);
            info.mDensity.init(1.0f, "density", "濃さ", &info.mParamObj);
            info.mDensityDrc.init(1.0f, "density_drc", "濃さ（DRC）", &info.mParamObj);
            info.mUseDensityDrc.init(false, "use_density_drc", "濃さとTVとDRCでわける",
                                     &info.mParamObj);
            info.mDebugTexturePage.setUp(cascade_num, name, heap);
        }
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::SSAO)) {
        mSSAO = new (heap, 8) agl::sdw::SSAO();
        mSSAO->initialize(cascade_num, heap);
        mSSAO->removeObj(&mSSAO->mParamObj);
        this->addObj(&mSSAO->mParamObj, "ssao_parameter");
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::MaskedLight) &&
        mConfig->shouldCreateFeature(ModelSceneConfig::Feature::LightPrePass)) {
        MaskedLightShadow* shadows =
            new (heap, 8, std::nothrow) MaskedLightShadow[cMaskedLightShadowNum];
        if (shadows != nullptr) {
            mMaskedLightShadowNum = cMaskedLightShadowNum;
            mMaskedLightShadows = shadows;
        }
        for (s32 i = 0; i < mMaskedLightShadowNum; ++i)
            mMaskedLightShadows[i].initialize(cascade_num, this,
                                              &ModelSceneShadow::depthShadowCallback_, heap);
    }

    ORUtil::setNodeMetaIcon(this, ORUtil::Icon::Shadow, heap2);

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::ShadowMask)) {
        mShadowMask = new (heap, 8) agl::sdw::ShadowMask();
        mShadowMask->initialize(cascade_num, 0x80, heap);
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::ShadowPrePass)) {
        mShadowPrePass = new (heap, 8) agl::sdw::ShadowPrePass();
        mShadowPrePass->initialize(cascade_num, heap);
    }

    reset();
}

}  // namespace gsys
