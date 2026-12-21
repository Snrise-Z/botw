#include <gsys/gsysModelSceneShadow.h>

#include <basis/seadNew.h>
#include <common/aglTextureData.h>
#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysMaskedLight.h>
#include <gsys/gsysModelDrawObj.h>
#include <gsys/gsysModelRenderQueue.h>
#include <gsys/gsysModelRenderUnitSortNode.h>
#include <gsys/gsysModelSceneConfig.h>
#include <gsys/gsysModelSceneContext.h>
#include <gsys/gsysModelSceneEnv.h>
#include <gsys/gsysModelUnit.h>
#include <gsys/gsysModelUnitDrawArray.h>
#include <gsys/gsysORUtil.h>
#include "KingSystem/Graphics/gsysLayer3D.h"

namespace gsys {

using DepthShadowCallbackArg = agl::sdw::DepthShadow::CallbackArg;

// NON_MATCHING: the register allocation and the instruction scheduling of the string temporaries
// differ (the original keeps this in one register while our build spills and reloads it, and the
// string temporaries are set up in a different order), and the frame is 16 bytes smaller. Every
// allocation, loop bound, call and field offset is identical.
void ModelSceneShadow::DepthShadowInfo::initialize(
    int cascade_num, const ModelSceneConfig* config, ModelSceneShadow* shadow,
    void (ModelSceneShadow::*callback)(const agl::sdw::DepthShadow::CallbackArg&) const,
    sead::Heap* heap) {
    mLight = nullptr;

    mLightName.init(sead::SafeString::cEmptyString, "light_name", "light_name", this);
    mLightType.init(sead::SafeString::cEmptyString, "light_type", "light_type", this);

    const s32 cascade_num_cfg =
        sead::Mathi::max(sead::Mathi::max(config->getDepthShadowParam(0).cascade_num.ref(), 1),
                         config->getDepthShadowParam(1).cascade_num.ref());
    const s32 depth_shadow_cascade_num = cascade_num_cfg != 1 ? cMaxCascadeNum : 1;

    if (cascade_num >= 1) {
        agl::sdw::DepthShadow* depth_shadows =
            new (heap, 8, std::nothrow) agl::sdw::DepthShadow[cascade_num];
        if (depth_shadows != nullptr) {
            mCascadeNum = cascade_num;
            mDepthShadows = depth_shadows;
        }

        const s32 camera_num = cascade_num * depth_shadow_cascade_num;

        sead::DirectCamera* cameras = new (heap, 8, std::nothrow) sead::DirectCamera[camera_num];
        if (cameras != nullptr) {
            mCameraNum = cascade_num;
            mCameraCascadeNum = depth_shadow_cascade_num;
            mCameras = cameras;
        }

        sead::DirectProjection* projections =
            new (heap, 8, std::nothrow) sead::DirectProjection[camera_num];
        if (projections != nullptr) {
            mProjectionNum = cascade_num;
            mProjectionCascadeNum = depth_shadow_cascade_num;
            mProjections = projections;
        }
    }

    agl::sdw::DepthShadow::CreateArg arg;
    arg.mCascadeNum = depth_shadow_cascade_num;

    for (s32 i = 0; i < mCascadeNum; ++i) {
        agl::sdw::DepthShadow& depth_shadow = mDepthShadows[i];
        depth_shadow.initialize(arg, heap);

        depth_shadow.mpCallback = new (depth_shadow.mCallbackStorage)
            sead::Delegate1<const ModelSceneShadow, const DepthShadowCallbackArg&>(
                shadow, reinterpret_cast<void (ModelSceneShadow::*)(const DepthShadowCallbackArg&)>(
                            callback));

        depth_shadow.mShadowMap.mType = 0;
        depth_shadow.mShadowMap.mForceArray = config->isDepthShadowForceArray();
        depth_shadow.mShadowMap.mUse16Unorm = true;

        depth_shadow.mCascadeNum =
            sead::Mathi::max(sead::Mathi::min(depth_shadow.mUnits.size(),
                                              config->getDepthShadowParam(0).cascade_num.ref()),
                             1);

        for (s32 j = 0; j < depth_shadow_cascade_num; ++j) {
            agl::sdw::DepthShadowUnit& unit = depth_shadow.getUnit(j);
            unit.mMatrixCalcType = config->getDepthShadowParam(0).use_uniform_mtx.ref();
            depth_shadow.mCascadeNear.ref()[j] = config->getDepthShadowParam(0).near[j].ref();
            depth_shadow.mNearFarMarginArray.ref()[j] = config->getDepthShadowNearFarMargin();
        }

        depth_shadow.mCascadeNear.ref()[depth_shadow.mCascadeNum.ref()] =
            config->getDepthShadowParam(0).far.ref();
    }
}

// NON_MATCHING: the destructor stores the class's own vtable before its body, a store the original
// does not have (its class vtable is the same as the base's, and the store is overwritten by the
// base destructor right after); the rest differs only in register allocation.
ModelSceneShadow::DepthShadowInfo::~DepthShadowInfo() {
    if (mDepthShadows != nullptr) {
        delete[] mDepthShadows;
        mDepthShadows = nullptr;
        mCascadeNum = 0;
    }

    if (mCameras != nullptr) {
        delete[] mCameras;
        mCameras = nullptr;
        mCameraNum = 0;
        mCameraCascadeNum = 0;
    }

    if (mProjections != nullptr) {
        delete[] mProjections;
        mProjections = nullptr;
        mProjectionNum = 0;
        mProjectionCascadeNum = 0;
    }
}

// NON_MATCHING: the register allocation, the instruction scheduling and the stack slots of the
// temporaries differ (the create argument and the shadow map size are swapped, and the values that
// survive the allocation calls are spilled to different slots). Every allocation, loop bound, call
// and field offset is identical.
void ModelSceneShadow::MaskedLightShadow::initialize(
    int count, ModelSceneShadow* shadow,
    void (ModelSceneShadow::*callback)(const agl::sdw::DepthShadow::CallbackArg&) const,
    sead::Heap* heap) {
    if (count >= 1) {
        agl::sdw::DepthShadow* depth_shadows =
            new (heap, 8, std::nothrow) agl::sdw::DepthShadow[count];
        if (depth_shadows != nullptr) {
            mDepthShadowCount = count;
            mDepthShadows = depth_shadows;
        }

        sead::DirectCamera* cameras = new (heap, 8, std::nothrow) sead::DirectCamera[count];
        if (cameras != nullptr) {
            mCameraCount = count;
            mCameras = cameras;
        }

        sead::DirectProjection* projections =
            new (heap, 8, std::nothrow) sead::DirectProjection[count];
        if (projections != nullptr) {
            mProjectionCount = count;
            mProjections = projections;
        }
    }

    // The masked light shadows only ever use a single cascade.
    agl::sdw::DepthShadow::CreateArg arg;
    arg.mCascadeNum = 1;

    const s32 depth_shadow_num = mDepthShadowCount;
    agl::sdw::DepthShadow* depth_shadow = mDepthShadows;

    for (s32 i = 0; i < depth_shadow_num; ++i, ++depth_shadow) {
        depth_shadow->initialize(arg, heap);

        depth_shadow->mpCallback = new (depth_shadow->mCallbackStorage)
            sead::Delegate1<const ModelSceneShadow, const DepthShadowCallbackArg&>(
                shadow, reinterpret_cast<void (ModelSceneShadow::*)(const DepthShadowCallbackArg&)>(
                            callback));

        depth_shadow->mShadowMap.setSize(sead::Vector2i(0x100, 0x100));
        depth_shadow->mShadowMap.mType = 0;
        depth_shadow->mShadowMap.mForceArray = false;
        depth_shadow->mShadowMap.mUse16Unorm = true;
    }
}

ModelSceneShadow::MaskedLightShadow::~MaskedLightShadow() {
    if (mDepthShadows != nullptr) {
        delete[] mDepthShadows;
        mDepthShadows = nullptr;
        mDepthShadowCount = 0;
    }

    if (mCameras != nullptr) {
        delete[] mCameras;
        mCameras = nullptr;
        mCameraCount = 0;
    }

    if (mProjections != nullptr) {
        delete[] mProjections;
        mProjections = nullptr;
        mProjectionCount = 0;
    }
}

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
        this->addObj(&mStaticDepthShadowParamObj, "static_depth_shadow_parameter");
        mStaticDepthShadowLightName.init(sead::SafeString::cEmptyString, "light_name", "light_name",
                                         &mStaticDepthShadowParamObj);

        agl::sdw::StaticDepthShadow::CreateArg arg;
        arg.mWidth = mConfig->getStaticSdwWidth();
        arg.mDepthFormat = mConfig->getStaticDepthShadowDepthFormat();
        arg.mShadowMapFormat = mConfig->getStaticDepthShadowDepthShadowMapFormat();
        mStaticDepthShadow.initialize(arg, heap);

        mFlags |= Flag_StaticDepthShadowCreated;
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

// NON_MATCHING: the cascade mask and the depth shadow lookup are allocated to different registers;
// the logic is identical.
int ModelSceneShadow::checkInsideAndUpdateBounding(int view_index,
                                                   const sead::Sphere<sead::Vector3f>& bound,
                                                   int lod, float distance, u32 cascade) {
    agl::sdw::DepthShadow& depth_shadow = mDepthShadowInfo.getDepthShadow(view_index);

    // The cascades the bound cannot be inside of are handed to the depth shadow as already
    // checked: the cascades that are not part of the mask and the cascades that are further away
    // than their threshold.
    sead::BitFlag<u32> flag(~cascade);
    for (s32 i = 0; i < DepthShadowInfo::cMaxCascadeNum; ++i) {
        if (flag.isOffBit(i) && distance < mConfig->getDepthShadowRefValueThreshold(i))
            flag.setBit(i);
    }

    return (depth_shadow.*depth_shadow.mpCheckBoundingSphere)(bound, lod, flag);
}

// NON_MATCHING: the cascade mask and the depth shadow lookup are allocated to different registers;
// the logic is identical.
int ModelSceneShadow::checkInsideAndUpdateBounding(int view_index, const sead::BoundBox3f& bound,
                                                   int lod, float distance, u32 cascade) {
    agl::sdw::DepthShadow& depth_shadow = mDepthShadowInfo.getDepthShadow(view_index);

    // The cascades the bound cannot be inside of are handed to the depth shadow as already
    // checked: the cascades that are not part of the mask and the cascades that are further away
    // than their threshold.
    sead::BitFlag<u32> flag(~cascade);
    for (s32 i = 0; i < DepthShadowInfo::cMaxCascadeNum; ++i) {
        if (flag.isOffBit(i) && distance < mConfig->getDepthShadowRefValueThreshold(i))
            flag.setBit(i);
    }

    return (depth_shadow.*depth_shadow.mpCheckBoundingBox)(bound, lod, flag);
}

// NON_MATCHING: the floats of the clip plane are loaded as word pairs and moved into floating
// point registers instead of being loaded directly, and the stack slots of the frame differ; the
// logic is identical.
void ModelSceneShadow::updateDepthShadowMatrix_(
    agl::sdw::DepthShadow* depth_shadow, int index,
    const sead::UnsafeArray<ModelRenderQueue, 5>& queues, bool param,
    const sead::Matrix34f& view_matrix, const sead::Matrix44f& projection_matrix) {
    depth_shadow->updateSceneMatrix(view_matrix, projection_matrix);

    for (s32 i = 0; i < ModelSceneConfig::cDepthShadowClipPlaneNum; ++i) {
        if ((mConfig->getDepthShadowClipPlaneEnable() & (1 << i)) == 0)
            continue;

        const sead::Vector4f& clip = mConfig->getDepthShadowClipPlane(i);
        sead::Plane3f plane(sead::Vector3f(clip.x, clip.y, clip.z), clip.w);
        plane.mNormal.normalize();
        depth_shadow->clipByPlane(plane);
    }

    for (s32 i = 0; i < mClipPlaneNum; ++i) {
        const ClipPlane& clip_plane = getClipPlane(i);
        if (clip_plane.mEnabled)
            depth_shadow->clipByPlane(clip_plane.mPlane);
    }

    depth_shadow->updatePlaneClipInfo();

    depth_shadow->mBoundingCalcType.ref() = mConfig->isDepthShadowCheckOnly() ? 2 : 1;
    depth_shadow->updateShadowMatrix();
}

// NON_MATCHING: the corners of the bounds stay in vector registers instead of the stack slots the
// original spills them to, the queue pointers are loaded in a different order and the bounds of
// the draw objects are expanded in a different loop layout; the logic is identical.
void ModelSceneShadow::calcViewStaticDepthShadow_(ModelSceneContext* context) {
    if ((mFlags & Flag_StaticDepthShadowEnabled) != 0) {
        mStaticDepthShadow.mIsEnable = true;
    } else if (!mStaticDepthShadow.mIsEnable && !mStaticDepthShadow.mIsEnableAlways) {
        return;
    }

    if (mStaticDepthShadowLight != nullptr)
        mStaticDepthShadow.mLightDir =
            mStaticDepthShadowLight->getBacksideDirection(context->mViewIndex);

    mStaticDepthShadowBounds.setUndef();

    // The static depth shadow covers the shadow casters that are queued for the translucent z
    // pre-pass of the view.
    const ModelRenderQueue& queue =
        (*context->mRenderQueues)[static_cast<s32>(ModelSceneContext::QueueType::XluZPrePass)];
    const s32 unit_num = queue.mUnitNum;
    if (unit_num < 1)
        return;

    for (s32 i = 0; i < unit_num; ++i) {
        const ModelRenderUnitSortNode* node = queue.mUnits[i];
        if ((node->mFlags & ModelRenderUnitSortNode::Flag_CastsStaticDepthShadow) == 0)
            continue;

        ModelRenderUnit* unit = node->mUnit;
        ModelUnitDrawArray* draw_array = unit->getModelUnit()->getDrawArray();
        if (draw_array != nullptr) {
            const s32 draw_obj_num = draw_array->getSize();
            if (draw_obj_num < 1)
                continue;

            const ModelDrawObj* const* draw_objs =
                static_cast<const ModelDrawObj* const*>(draw_array->mDrawData);
            for (s32 j = 0; j < draw_obj_num; ++j) {
                const sead::Sphere<sead::Vector3f>& bound = draw_objs[j]->mOcclusionQuery.mSphere;
                const sead::Vector3f& center = bound.getCenter();
                const f32 radius = bound.getRadius();
                expandStaticDepthShadowBounds_(
                    sead::Vector3f(center.x - radius, center.y - radius, center.z - radius),
                    sead::Vector3f(center.x + radius, center.y + radius, center.z + radius));
            }
        } else {
            const s32 sub_mesh_num = unit->getSubMeshNum(0);
            if (sub_mesh_num > 1) {
                sead::BoundBox3f aabb;
                for (s32 j = 0; j < sub_mesh_num; ++j) {
                    if (!unit->getSubMeshBoundAABB(0, j, &aabb))
                        continue;

                    expandStaticDepthShadowBounds_(aabb.mMin, aabb.mMax);
                }
            } else {
                sead::Sphere<sead::Vector3f> bound(sead::Vector3f::zero, 0.0f);
                unit->getBoundSphere(&bound);
                const sead::Vector3f& center = bound.getCenter();
                const f32 radius = bound.getRadius();
                expandStaticDepthShadowBounds_(
                    sead::Vector3f(center.x - radius, center.y - radius, center.z - radius),
                    sead::Vector3f(center.x + radius, center.y + radius, center.z + radius));
            }
        }
    }

    if (mStaticDepthShadowBounds.isUndef())
        return;

    mStaticDepthShadow.mShadowBox = mStaticDepthShadowBounds;
    mStaticDepthShadow.updateShadowMatrix();

    // The static depth shadow draws with the camera and the projection it built into its own view.
    context->calcView(7, mStaticDepthShadow.mCamera.getMatrix(), mStaticDepthShadow.mProjection,
                      mStaticDepthShadow.mCamera.getMatrix());
}

// NON_MATCHING: register allocation and instruction scheduling differ: the address of the masked
// light shadow is recomputed for each of its fields instead of being kept, and the loads of the
// light matrices and the display type are scheduled around the early out differently; the logic
// is identical.
void ModelSceneShadow::calcViewMaskedLightShadow(ModelSceneContext* context) {
    const s8 display_type = context->mLayer->mDisplayType;
    const s32 param_index = static_cast<u8>(display_type) < 2 ? display_type : 0;

    if (mMaskedLightShadowNum < 1)
        return;

    const ModelSceneConfig::DepthShadowParam& param = mConfig->getDepthShadowParam(param_index);
    const u8 view_index = context->mViewIndex;
    const s32 view_mask = 1 << view_index;

    for (s32 i = 0; i < mMaskedLightShadowNum; ++i) {
        MaskedLightShadow& shadow = getMaskedLightShadow(i);
        const MaskedLight* light = shadow.mLight;
        if (light == nullptr)
            continue;

        if ((light->mEnableShadowCtx.ref() & view_mask) <= 0)
            continue;

        sead::Matrix34f light_view;
        light->getLightViewMtx(&light_view);
        if (shadow.mIsLightViewOverride) {
            sead::Matrix34f rot;
            rot.makeRT(shadow.mLightViewRotate, shadow.mLightViewTrans);
            light_view.setMul(rot, light_view);
        }

        sead::Matrix44f light_projection;
        if (shadow.mIsLightProjOverride) {
            sead::PerspectiveProjection projection(shadow.mLightProjNear, shadow.mLightProjFar,
                                                   shadow.mLightProjFovy, shadow.mLightProjAspect);
            light_projection = projection.getProjectionMatrix();
        } else {
            light->getLightProjectionMtx(&light_projection);
        }

        agl::sdw::DepthShadow& depth_shadow = shadow.getDepthShadow(view_index);
        depth_shadow.mShadowMap.mEnableHiZ = mConfig->isDepthShadowEnableHiZ();
        depth_shadow.mIsDirectional = false;
        depth_shadow.mLightMatrix.update(light_view, light_projection);

        depth_shadow.mDepthClamp.ref() = light->mIsEnableShadowDepthClamp.ref();

        agl::sdw::DepthShadowUnit& unit = depth_shadow.getUnit(0);
        unit.mMatrixCalcType.ref() = param.use_uniform_mtx.ref() ? 2 : 0;
        depth_shadow.mCascadeNear.ref()[0] = param.near[0].ref();
        depth_shadow.mCascadeNear.ref()[depth_shadow.mCascadeNum.ref()] = param.far.ref();

        sead::Camera* camera;
        if ((mFlags & Flag_UseRenderCamera) != 0)
            camera = context->mLayer->mRenderCamera != nullptr ? context->mLayer->mRenderCamera :
                                                                 &agl::lyr::Layer::sDefaultCamera;
        else
            camera = context->mLayer->getRenderCamera();

        updateDepthShadowMatrix_(&depth_shadow, view_index, *context->mRenderQueues, false,
                                 camera->getMatrix(),
                                 context->mViews[0].mCulling.mProjectionMatrix);

        sead::DirectCamera& direct_camera = shadow.getCamera(view_index);
        direct_camera.setMatrix(unit.mViewMatrix);
        direct_camera.updateViewMatrix();

        sead::DirectProjection& direct_projection = shadow.getProjection(view_index);
        direct_projection.setProjectionMatrix(unit.mProjectionMatrix,
                                              sead::Graphics::cDevicePosture_Same);

        context->calcView(i + 8, direct_camera.getMatrix(), direct_projection,
                          direct_camera.getMatrix());

        light->setShadowMap(view_index, depth_shadow.mShadowMap.mpCurrentSampler,
                            unit.mShadowProjMatrix);
    }
}

// NON_MATCHING: the loads of the view frustum, the shadow mask and the view index are scheduled
// differently around the call; the logic is identical.
void ModelSceneShadow::calcViewGPU(const ModelSceneContext& context) {
    if (mShadowMask == nullptr)
        return;

    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ShadowMask))
        return;

    if ((mShadowMask->mCalcFlags & agl::sdw::ShadowMask::CalcFlag_Enable) == 0)
        return;

    const agl::TextureData* depth_target = context.mFrameBuffer->getRenderTargetDepth();
    const s32 width = sead::Mathi::max(static_cast<s32>(depth_target->getWidth()), 1);
    const s32 min_height = depth_target->getMinHeight_();
    const s32 height = sead::Mathi::max(min_height, static_cast<s32>(depth_target->getHeight()));

    const ModelRenderContext::View& view = *context.mViews;
    mShadowMask->calcGPU(context.mViewIndex, view.mCulling.mViewMatrix,
                         view.mCulling.mProjectionMatrix, view.mCulling.mNearDistance,
                         view.mCulling.mFarDistance, view.mCulling.mTanHalfFovy,
                         view.mCulling.mAspect, width, height);
}

}  // namespace gsys
