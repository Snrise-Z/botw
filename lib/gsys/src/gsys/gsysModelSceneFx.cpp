#include <gsys/gsysModelSceneFx.h>

#include <effect/aglFxCloud.h>
#include <effect/aglFxDecalAoMgr.h>
#include <effect/aglFxDecalDrawer.h>
#include <effect/aglFxDecalSimple.h>
#include <effect/aglFxDecalTrailMgr.h>
#include <effect/aglFxNormalDrawer.h>
#include <effect/aglFxRadialBlur.h>
#include <effect/aglFxVolumeMask.h>
#include <environment/aglEnvObjMgr.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <sdw/aglShadowPrePass.h>

#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"
#include "KingSystem/Graphics/aglFxOfxBase.h"
#include "gsys/gsysEffectLensFlareMgr.h"
#include "gsys/gsysEffectModelDrawMgr.h"
#include "gsys/gsysEffectRadialBlurMgr.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysModelSceneShadow.h"
#include "gsys/gsysOfxLargeLensFlareRig.h"
#include "gsys/gsysOfxLensFlareRig.h"
#include "gsys/gsysParticleScene.h"
#include "gsys/gsysRenderBufferContext.h"

namespace gsys {

ModelSceneFx::CreateArg::CreateArg() : mNumViews(1) {}

ModelSceneFx::ModelSceneFx() {}

// NON_MATCHING: the loop-bound and loop-header loads are scheduled in a different order and use
// different registers; the same rigs are cast and bound in the same order with the same calls.
void ModelSceneFx::bind(Model* model) {
    // Drops the hooks the model still has on the rigs before they bind to it again.
    unbind(model);

    if (mOfxMgr == nullptr)
        return;

    const s32 num_large_rigs = mEnvObjMgr->getObjectNum(OfxLargeLensFlareRig::sTypeInfo->id);
    for (s32 i = 0; i < num_large_rigs; ++i) {
        // Every environment object of a rig type is a rig of that type, so the cast result is
        // used directly, as the original does.
        OfxLargeLensFlareRig* rig = sead::DynamicCast<OfxLargeLensFlareRig>(
            mEnvObjMgr->getObject(OfxLargeLensFlareRig::sTypeInfo->id, i));
        rig->bind(model);
    }

    const s32 num_rigs = mEnvObjMgr->getObjectNum(OfxLensFlareRig::sTypeInfo->id);
    for (s32 i = 0; i < num_rigs; ++i) {
        OfxLensFlareRig* rig = sead::DynamicCast<OfxLensFlareRig>(
            mEnvObjMgr->getObject(OfxLensFlareRig::sTypeInfo->id, i));
        rig->bind(model);
    }
}

void ModelSceneFx::unbind(Model* model) {
    if (mOfxMgr == nullptr)
        return;

    const s32 num_large_rigs = mEnvObjMgr->getObjectNum(OfxLargeLensFlareRig::sTypeInfo->id);
    for (s32 i = 0; i < num_large_rigs; ++i) {
        for (s32 unit_index = 0; unit_index < model->getUnits().size(); ++unit_index) {
            OfxLargeLensFlareRig* rig = sead::DynamicCast<OfxLargeLensFlareRig>(
                mEnvObjMgr->getObject(OfxLargeLensFlareRig::sTypeInfo->id, i));
            mOfxLargeLensFlareResMgr->release(rig, model, unit_index);
        }
    }

    const s32 num_rigs = mEnvObjMgr->getObjectNum(OfxLensFlareRig::sTypeInfo->id);
    for (s32 i = 0; i < num_rigs; ++i) {
        for (s32 unit_index = 0; unit_index < model->getUnits().size(); ++unit_index) {
            OfxLensFlareRig* rig = sead::DynamicCast<OfxLensFlareRig>(
                mEnvObjMgr->getObject(OfxLensFlareRig::sTypeInfo->id, i));
            mOfxLensFlareResMgr->release(rig, model, unit_index);
        }
    }
}

void ModelSceneFx::calcOccludedEffect(ParticleScene* particle_scene) {
    if (!mOfxMgr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OccludedEffect))
        return;

    particle_scene->mEffectLensFlareMgr->setLensFlare(*mOfxMgr);
    mOfxMgr->calc();
    if (mOfxLensFlareResMgr)
        mOfxLensFlareResMgr->update();
    if (mOfxLargeLensFlareResMgr)
        mOfxLargeLensFlareResMgr->update();
}

void ModelSceneFx::calc(ParticleScene* particle_scene) {
    if (mRadialBlur != nullptr &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::RadialBlur)) {
        particle_scene->mEffectRadialBlurMgr->setRadialBlur(particle_scene, *mRadialBlur);
        mRadialBlur->calc();
    }

    if (mCloud != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Cloud) &&
        mCloud->isEnable()) {
        mCloud->setCloudTexScale(mCloudTexScale);
        mCloud->calc();
    }
}

bool ModelSceneFx::isCloudEnabled() const {
    if (mCloud == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Cloud))
        return false;
    return mCloud->isEnable();
}

static_assert(sizeof(OfxRig<OfxLensFlareImpl>::OfxObj) == 0x28, "OfxObj size mismatch");
static_assert(sizeof(OfxRig<OfxLensFlareImpl>::OfxHook) == 0x50, "OfxHook size mismatch");
static_assert(sizeof(ModelSceneFx::OfxResMgr<OfxLensFlareRig, OfxLensFlareImpl>) == 0x68,
              "OfxResMgr size mismatch");

template <typename Rig, typename Impl>
ModelSceneFx::OfxResMgr<Rig, Impl>::~OfxResMgr() {
    mFreeObjs.freeBuffer();
    mUsedObjs.freeBuffer();
    mObjBuffer.freeBuffer();
    mFreeHooks.freeBuffer();
    mUsedHooks.freeBuffer();
    mHookBuffer.freeBuffer();
}

template <typename Rig, typename Impl>
void ModelSceneFx::OfxResMgr<Rig, Impl>::initialize(int num_objs, int num_hooks,
                                                    agl::env::EnvObjMgr* env_obj_mgr,
                                                    agl::fx::OccludedEffectMgr* ofx_mgr,
                                                    sead::Heap* heap) {
    mObjBuffer.tryAllocBuffer(num_objs, heap);
    mFreeObjs.allocBuffer(num_objs, heap, sizeof(void*));
    mUsedObjs.allocBuffer(num_objs, heap, sizeof(void*));
    for (int i = 0; i < num_objs; ++i) {
        Obj* obj = &mObjBuffer[i];
        obj->mIndex = i;
        obj->mOfx = ofx_mgr->getOfx<Impl>(i);
        obj->mHook = nullptr;
        mFreeObjs.pushBack(obj);
        obj->mOfx->setEnable(false);
        obj->mOfx->setEditable(false);
    }

    mHookBuffer.tryAllocBuffer(num_hooks, heap);
    mFreeHooks.allocBuffer(num_hooks, heap, sizeof(void*));
    mUsedHooks.allocBuffer(num_hooks, heap, sizeof(void*));
    for (int i = 0; i < num_hooks; ++i) {
        Hook* hook = &mHookBuffer[i];
        hook->clearBinding();
        mFreeHooks.pushBack(hook);
    }
}

// NON_MATCHING: register allocation and loop rotation differ; the logic is identical.
template <typename Rig, typename Impl>
void ModelSceneFx::OfxResMgr<Rig, Impl>::update() {
    mFreeObjs.clear();
    mUsedObjs.clear();

    for (int i = 0; i < mObjBuffer.size(); ++i) {
        Obj* obj = &mObjBuffer[i];
        obj->mOfx->setEnable(false);
        obj->mHook = nullptr;
        mFreeObjs.pushBack(obj);
    }

    for (int i = 0; i < mUsedHooks.size(); ++i) {
        Hook* hook = mUsedHooks[i];
        hook->mPrevState = hook->mState;
        hook->mState = hook->mRig != nullptr ? 0 : -1;
        hook = mUsedHooks[i];
        if (hook->mPrevState != 0 && hook->mRig != nullptr && hook->mRig->isEnable() &&
            hook->mRig->getPresetIndex() != -1) {
            Obj* obj = mFreeObjs.popBack();
            if (obj != nullptr) {
                obj->mHook = hook;
                obj->mOfx->setEnable(true);
                hook->mObj = obj;
                mUsedObjs.pushBack(obj);
            } else {
                hook->mObj = nullptr;
            }
        } else {
            hook->mObj = nullptr;
        }
    }

    for (int i = 0; i < mUsedObjs.size(); ++i) {
        Obj* obj = mUsedObjs[i];
        if (obj->mPresetIndex != obj->mHook->mRig->getPresetIndex()) {
            auto* ofx = obj->mOfx;
            ofx->loadPresetByIndex(obj->mHook->mRig->getPresetIndex(), false);
            obj->mPresetIndex = obj->mHook->mRig->getPresetIndex();
        }
    }
}

template <typename Rig, typename Impl>
void ModelSceneFx::OfxResMgr<Rig, Impl>::release(OfxRig<Impl>* rig, Model* model, s32 index) {
    for (;;) {
        bool restart = false;
        for (auto it = mUsedHooks.begin(), end = mUsedHooks.end(); it != end; ++it) {
            if (it->mRig != rig || it->mModel != model || it->mKey.model_unit_index != index)
                continue;

            it->mModel = nullptr;
            it->mKey.reset();
            model->erase(index, &*it);
            freeHook(&*it);
            restart = true;
            break;
        }
        if (!restart)
            return;
    }
}

void ModelSceneFx::calcView(const ModelSceneContext& scene_context) {
    if (mRadialBlur == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::RadialBlur))
        return;

    // The blur is calculated from the first view of the context.
    mRadialBlur->calcView(scene_context.mViewIndex, scene_context.mViews[0].mViewMatrix,
                          scene_context.mViews[0].mCulling.mProjectionMatrix);
}

void ModelSceneFx::calcViewOccludedEffect(const ModelSceneContext& scene_context) {
    if (mOfxMgr == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OccludedEffect))
        return;

    const ModelRenderContext::View& view = scene_context.mViews[scene_context.mParticlePassIndex];
    mOfxMgr->calcView(scene_context.mViewIndex, view.mViewMatrix, view.mCulling.mProjectionMatrix,
                      view.mCulling.mNearDistance, view.mCulling.mFarDistance, view.mCulling.mFovy,
                      view.mCulling.mAspect, view.mCulling.mOffset);
}

void ModelSceneFx::calcGPU() {
    if (mOfxMgr != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OccludedEffect))
        mOfxMgr->updateGPU();

    if (mRadialBlur != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::RadialBlur))
        mRadialBlur->updateGPU();

    if (mDecalAoMgr != nullptr && mConfig->mUseDecalAo.ref() &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        mDecalAoMgr->updateGPU();
}

void ModelSceneFx::attachHostIO(sead::hostio::Node* node) {}

void ModelSceneFx::drawOccludedEffect(agl::DrawContext* draw_context,
                                      const ModelSceneContext& context) const {
    if (mOfxMgr == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OccludedEffect))
        return;

    mOfxMgr->draw(draw_context, context.mViewIndex, *context.mFrameBuffer,
                  *context.ModelRenderContext::mViewport,
                  *context.mFrameBuffer->getRenderTargetDepth());
}

void ModelSceneFx::drawRadialBlur(agl::DrawContext* draw_context, ModelSceneContext* context,
                                  const agl::TextureData& texture) const {
    if (mRadialBlur == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::RadialBlur))
        return;

    if (mRadialBlur->mSharedData.mUsedNum < 1)
        return;

    mRadialBlur->allocReduceTexture(draw_context, context->mViewIndex, texture);
    mRadialBlur->draw(draw_context, context->mViewIndex, *context->mFrameBuffer, texture);
    mRadialBlur->freeReduceTexture(context->mViewIndex);
}

void ModelSceneFx::drawRadialBlur2D(agl::DrawContext* draw_context, ModelSceneContext* context,
                                    const agl::TextureData& texture0,
                                    const agl::TextureData& texture1) const {
    if (mRadialBlur == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::RadialBlur))
        return;

    if (((1u << context->mViewIndex) & mRadialBlur->mSharedData.mFlags) == 0)
        return;

    mRadialBlur->allocReduceTexture(draw_context, context->mViewIndex, texture1);
    mRadialBlur->draw2D(draw_context, context->mViewIndex, *context->mFrameBuffer, texture0,
                        texture1);
    mRadialBlur->freeReduceTexture(context->mViewIndex);
}

void ModelSceneFx::releaseWaterNormalModify(s32 view_index) const {
    mNormalDrawer->release(view_index);
}

void ModelSceneFx::calcDecal() {
    if (mDecalDrawer != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal) &&
        mDecalDrawer->isEnable())
        mDecalSimple->calc();

    if (mDecalAoMgr != nullptr && mConfig->mUseDecalAo.ref() &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        mDecalAoMgr->calc();

    if (mDecalTrailMgr != nullptr && mConfig->mUseDecalTrail.ref() &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        mDecalTrailMgr->calc();

    if (mNormalDrawer != nullptr &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::NormalDrawer))
        mNormalDrawer->calc();
}

bool ModelSceneFx::isDecalEnabled() const {
    if (mDecalDrawer == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        return false;
    return mDecalDrawer->isEnable();
}

bool ModelSceneFx::isVolumeMaskEnabled() const {
    if (mVolumeMask == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::VolumeMask))
        return false;
    return mVolumeMask->isEnable();
}

bool ModelSceneFx::isCloudDrawReduceBufffer() const {
    if (mCloud == nullptr)
        return false;
    return mCloud->isDrawReduceBuffer();
}

bool ModelSceneFx::isCloudDrawAllocBufffer() const {
    if (mCloud == nullptr)
        return false;
    return mCloud->isForceReduceBuffer();
}

void ModelSceneFx::drawDecalBG(agl::DrawContext* draw_context, ModelSceneContext* context) const {
    if (mDecalDrawer == nullptr || !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal) ||
        !mDecalDrawer->isEnable())
        return;

    if (mDecalAoMgr != nullptr && mConfig->mUseDecalAo.ref())
        mDecalAoMgr->updateDecal_draw(draw_context);
}

// NON_MATCHING: the compiler loads the AO and simple decal pointers before calculating
// the screen buffer address, rather than just before each draw.
void ModelSceneFx::drawDecal(agl::DrawContext* draw_context, ModelSceneContext* context,
                             const RenderBufferContext& buffer_context,
                             const ModelSceneShadow* shadow) const {
    if (!isDecalEnabled())
        return;

    const auto get_buffer = [&](s32 resolution) -> const RenderBufferContext::BufferData& {
        const s32 index = resolution == agl::fx::DecalDrawer::cResolutionMode_Half ? 1 : 0;
        return buffer_context.getContext(context->mViewIndex).mBufferData[index];
    };
    const auto draw = [&](agl::fx::DecalBase* decal) {
        const auto& buffer = get_buffer(mDecalDrawer->getResolutionMode());
        mDecalDrawer->draw(draw_context, context->mViewIndex, buffer.mDepth,
                           &buffer.mSampler1.getTextureData(), &buffer.mSampler2.getTextureData(),
                           decal);
    };

    if (mDecalAoMgr && mConfig->mUseDecalAo.ref() &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ShadowPrePass) &&
        shadow->mShadowPrePass->isUseDecalAo()) {
        const auto* pre_pass = shadow->mShadowPrePass;
        const auto& texture = pre_pass->getView(context->mViewIndex).mSampler.getTextureData();
        const auto& buffer = get_buffer(pre_pass->getResolutionMode());
        mDecalDrawer->preDrawAo(draw_context, context->mViewIndex, buffer.mDepth, &texture);
        mDecalAoMgr->getDecalAo().setIsAo(1);
        draw(&mDecalAoMgr->getDecalAo());
        mDecalDrawer->postDrawAo(draw_context, context->mViewIndex, &texture);
        mDecalAoMgr->draw(draw_context, context->mViewIndex);
    }

    if (mConfig->mUseDecalBuffer.ref()) {
        const auto& buffer = get_buffer(mDecalDrawer->getResolutionMode());
        mDecalDrawer->preDraw(draw_context, context->mViewIndex, buffer.mDepth);
        draw(mDecalSimple);
        mDecalDrawer->postDraw(draw_context, context->mViewIndex);
        mDecalDrawer->release(context->mViewIndex);
    }
}

// NON_MATCHING: the resolution mode of the decal drawer is read before the screen buffer lookup
// and the screen buffer index is materialised as a separate temporary; the same depth target,
// textures and trails are passed to the same draw calls.
void ModelSceneFx::drawDecalTrail(agl::DrawContext* draw_context, s32 view_index,
                                  const RenderBufferContext& buffer_context) const {
    if (mDecalTrailMgr == nullptr || !mConfig->mUseDecalTrail.ref() ||
        !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        return;

    if (mDecalTrailMgr->hasFlag(agl::fx::DecalTrailMgr::Flag_Mirror1))
        return;

    for (s32 i = 0; i < mDecalTrailMgr->getVisibleTrails().size(); ++i) {
        // The decals of the half resolution mode are drawn into the half resolution screen buffer.
        const s32 buffer_index =
            mDecalDrawer->getResolutionMode() == agl::fx::DecalDrawer::cResolutionMode_Half ? 1 : 0;
        const RenderBufferContext::BufferData& buffer =
            buffer_context.getContext(view_index).mBufferData[buffer_index];
        mDecalDrawer->draw(draw_context, view_index, buffer.mDepth,
                           &buffer.mSampler1.getTextureData(), &buffer.mSampler2.getTextureData(),
                           mDecalTrailMgr->getVisibleTrails()[i]);
    }
}

// NON_MATCHING: the resolution mode checks are ordered before the screen buffer lookups and the
// decal drawer resolution mode is read before the trail loop instead of inside it; the alpha
// pre-pass uses the shadow pre-pass resolution mode and the trail draws the decal drawer
// resolution mode, so the same pre-draw, trail draws and post-draw are issued.
void ModelSceneFx::drawDecalTrailShadowPrePassAlpha(agl::DrawContext* draw_context, s32 view_index,
                                                    const RenderBufferContext& buffer_context,
                                                    const agl::sdw::ShadowPrePass* shadow_pre_pass,
                                                    const agl::TextureData* texture) const {
    if (mDecalTrailMgr == nullptr || !mConfig->mUseDecalTrail.ref() ||
        !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        return;

    // The signed trails are the ones the shadow pre-pass draws at half resolution.
    if (!mDecalTrailMgr->hasFlag(agl::fx::DecalTrailMgr::Flag_Mirror1))
        return;

    // The screen buffer of the alpha pre-pass follows the shadow pre-pass resolution mode, while
    // the trails themselves are drawn into the buffer of the decal drawer; the two are independent
    // settings.
    const s32 prepass_buffer_index = shadow_pre_pass->getResolutionMode() == 1 ? 1 : 0;
    const RenderBufferContext::BufferData& prepass_buffer =
        buffer_context.getContext(view_index).mBufferData[prepass_buffer_index];
    mDecalDrawer->preDrawAo(draw_context, view_index, prepass_buffer.mDepth, texture);

    const s32 buffer_index =
        mDecalDrawer->getResolutionMode() == agl::fx::DecalDrawer::cResolutionMode_Half ? 1 : 0;
    const RenderBufferContext::BufferData& buffer =
        buffer_context.getContext(view_index).mBufferData[buffer_index];
    for (s32 i = 0; i < mDecalTrailMgr->getVisibleTrails().size(); ++i)
        mDecalDrawer->draw(draw_context, view_index, buffer.mDepth,
                           &buffer.mSampler1.getTextureData(), &buffer.mSampler2.getTextureData(),
                           mDecalTrailMgr->getVisibleTrails()[i]);

    mDecalDrawer->postDrawAo(draw_context, view_index, texture);
}

// NON_MATCHING: the resolution mode check is scheduled before the screen buffer lookup and the
// view index is reloaded for every use instead of kept in a temporary; the same pre-draw, particle
// draw, post-draw and pass texture are set up.
void ModelSceneFx::drawWaterNormalModify(agl::DrawContext* draw_context, ModelSceneContext* context,
                                         const RenderBufferContext& buffer_context) const {
    if (mNormalDrawer != nullptr &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::NormalDrawer) &&
        mNormalDrawer->isEnable()) {
        const s32 buffer_index =
            mNormalDrawer->getResolutionMode() == agl::fx::NormalDrawer::cResolutionMode_Half ? 1 :
                                                                                                0;
        const RenderBufferContext::BufferData& buffer =
            buffer_context.getContext(context->mViewIndex).mBufferData[buffer_index];
        mNormalDrawer->preDraw(draw_context, context->mViewIndex, buffer.mDepth);
        // 3 has no enumerator in ParticlePass yet.
        context->drawParticle(draw_context, buffer_context, static_cast<ParticlePass>(3),
                              ParticleShaderType::Normal, 0, nullptr);
        mNormalDrawer->postDraw(draw_context, context->mViewIndex,
                                &buffer.mSampler2.getTextureData());
        // 0x16 has no enumerator in PassTextureType yet.
        context->mPassTextures[0x16] =
            &mNormalDrawer->getContext(context->mViewIndex).getNormalSampler();
    }

    context->bindDefaultFrameBuffer(draw_context, false);
}

// NON_MATCHING: the cloud pointer is loaded before the cloud feature test instead of after it;
// the same cloud draw, render texture finish and frame buffer rebind are issued.
void ModelSceneFx::drawCloud(agl::DrawContext* draw_context,
                             const ModelSceneContext* context) const {
    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Cloud) && mCloud->isEnable())
        mCloud->draw(draw_context, context->mViewIndex, *context->mFrameBuffer, 0);

    if (mCloud->isForceReduceBuffer()) {
        mCloud->finishRenderTexture(draw_context, context->mViewIndex);
        context->bindDefaultFrameBuffer(draw_context, false);
    }
}

// NON_MATCHING: the view index and frustum fields are reloaded per call instead of kept in
// temporaries, and the cloud reduce buffer test and the view lookup are scheduled separately; the
// same set of GPU updates is issued with the same arguments. The cloud is updated with the view
// matrix of the render view and the projection matrix, near and far of its culling, like the
// original does.
void ModelSceneFx::calcViewGPU(const ModelSceneContext& context) {
    if (mOfxMgr != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OccludedEffect))
        mOfxMgr->updateViewGPU(context.mViewIndex, *context.mFrameBuffer);

    if (mRadialBlur != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::RadialBlur))
        mRadialBlur->updateViewGPU(context.mViewIndex);

    if (mDecalDrawer != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal) &&
        mDecalDrawer->isEnable()) {
        mDecalDrawer->calcGPU(context.mViewIndex);
        const agl::cull::ViewFrustumCulling& culling = context.mViews[0].mCulling;
        mDecalSimple->calcGPU(context.mViewIndex, culling.mViewMatrix, culling.mProjectionMatrix,
                              culling.mNearDistance, culling.mFarDistance, culling.mTanHalfFovy,
                              culling.mAspect);
    }

    if (mDecalAoMgr != nullptr && mConfig->mUseDecalAo.ref() &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal)) {
        const agl::cull::ViewFrustumCulling& culling = context.mViews[0].mCulling;
        mDecalAoMgr->calcGPU(context.mViewIndex, culling.mViewMatrix, culling.mProjectionMatrix,
                             culling.mNearDistance, culling.mFarDistance, culling.mTanHalfFovy,
                             culling.mAspect);
    }

    if (mDecalTrailMgr != nullptr && mConfig->mUseDecalTrail.ref() &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal)) {
        const agl::cull::ViewFrustumCulling& culling = context.mViews[0].mCulling;
        mDecalTrailMgr->calcGPU(context.mViewIndex, culling.mViewMatrix, culling.mProjectionMatrix,
                                culling.mNearDistance, culling.mFarDistance, culling.mTanHalfFovy,
                                culling.mAspect);
    }

    if (mNormalDrawer != nullptr &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::NormalDrawer)) {
        const agl::cull::ViewFrustumCulling& culling = context.mViews[0].mCulling;
        mNormalDrawer->calcGPU(context.mViewIndex, culling.mViewMatrix, culling.mNearDistance,
                               culling.mFarDistance, 1280.0f, 720.0f);
    }

    if (mCloud != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Cloud) &&
        mCloud->isEnable()) {
        const ModelRenderContext::View& view = context.mViews[context.mParticlePassIndex];
        mCloud->updateViewGPU(context.mViewIndex, view.mViewMatrix, view.mCulling.mProjectionMatrix,
                              view.mCulling.mNearDistance, view.mCulling.mFarDistance,
                              !mCloud->isForceReduceBuffer(), 0);
    }
}

// NON_MATCHING: the original keeps the cascade index of the projection loop narrow and
// materialises the screen buffer pointer once, while here the index is widened, the pointer is
// carried across the calls, and the cascade count and sampler of the shadow map are scheduled
// differently; the same render info, view info, shadow maps, mask allocation, draw and frame
// buffer binding are issued in the same order with the same arguments.
void ModelSceneFx::drawVolumeMask(agl::DrawContext* draw_context, ModelSceneContext* context,
                                  const RenderBufferContext& buffer_context,
                                  const ModelSceneShadow* shadow) const {
    if (mVolumeMask == nullptr ||
        !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::VolumeMask) ||
        !mVolumeMask->isEnable())
        return;

    const RenderBufferContext::Context& screen_buffer =
        buffer_context.getContext(context->mViewIndex);
    const agl::sdw::DepthShadow& depth_shadow =
        shadow->mDepthShadowInfo.getDepthShadow(context->mViewIndex);

    const ModelRenderContext::View& view = context->mViews[0];

    // The ray march reads one projection and one depth range per shadow cascade.
    sead::SafeArray<sead::Matrix44f, 4> projections;
    sead::SafeArray<f32, 4> amps;
    const s32 cascade_num = depth_shadow.mCascadeNum.ref();
    for (s32 i = 0; i < cascade_num; ++i) {
        projections[i] = depth_shadow.getUnit(i).mShadowProjMatrix;
        amps[i] = depth_shadow.mCascadeNear.ref()[i];
    }

    const agl::TextureData& color_target =
        *screen_buffer.mBufferData[0].mRenderBuffer.getRenderTargetColor(0);
    mVolumeMask->setRenderInfo(
        context->mViewIndex, sead::Mathu::max(static_cast<u32>(color_target.getWidth()), 1u),
        sead::Mathi::max(color_target.getMinHeight_(), static_cast<s32>(color_target.getHeight())));

    mVolumeMask->setViewInfo(context->mViewIndex, view.mCulling.mProjectionMatrix,
                             view.mCulling.mViewMatrix, view.mCulling.mNearDistance,
                             view.mCulling.mFarDistance);

    // The shadow maps the ray march samples are the ones the shadow map keeps, reduced or not.
    const agl::sdw::ShadowMap& shadow_map = depth_shadow.mShadowMap;
    s32 shadow_num = cascade_num;
    const agl::TextureSampler* shadow_sampler;
    if (shadow_map.mCreateQuarter.ref()) {
        shadow_num = sead::Mathi::max(shadow_map.mQuarterSizeCascadeNum.ref(), cascade_num);
        shadow_sampler = &shadow_map.mReduceSampler;
    } else if (shadow_map.mCreateHalf.ref()) {
        shadow_num = sead::Mathi::max(shadow_map.mHalfSizeCascadeNum.ref(), cascade_num);
        shadow_sampler = &shadow_map.mHalfSampler;
    } else {
        shadow_sampler = shadow_map.mpCurrentSampler;
    }
    mVolumeMask->setShadowMap(context->mViewIndex, shadow_num, *shadow_sampler,
                              projections.getBufferPtr(), amps.getBufferPtr());

    // The mask is drawn into the depth buffer of the finest screen buffer that has one.
    const u32 valid_flags = screen_buffer.mValidFlags;
    const s32 buffer_index =
        (valid_flags & RenderBufferContext::Context::ValidFlag_QuarterDepth) != 0 ? 2 :
        (valid_flags & RenderBufferContext::Context::ValidFlag_HalfDepth) != 0    ? 1 :
                                                                                    0;
    const RenderBufferContext::BufferData& buffer = screen_buffer.mBufferData[buffer_index];
    mVolumeMask->allocateMaskTexture(draw_context, context->mViewIndex);
    mVolumeMask->draw(draw_context, context->mViewIndex, buffer.mSampler1);

    context->bindDefaultFrameBuffer(draw_context, false);
}

void ModelSceneFx::releaseVolumeMaskTexture(s32 view_index) const {
    if (mVolumeMask != nullptr &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::VolumeMask) && mVolumeMask->isEnable())
        mVolumeMask->releaseMaskTexture(view_index);
}

void ModelSceneFx::drawDebug(agl::DrawContext* draw_context,
                             const ModelSceneContext& context) const {
    if (mOfxMgr != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OccludedEffect))
        mOfxMgr->drawDebug(draw_context, context.mViewIndex);

    if (mDecalAoMgr != nullptr && mConfig->mUseDecalAo.ref() &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        mDecalAoMgr->drawDebug(draw_context, context.mViewIndex);

    if (mVolumeMask != nullptr &&
        mConfig->isFeatureEnabled(ModelSceneConfig::Feature::VolumeMask) && mVolumeMask->isEnable())
        mVolumeMask->drawDebug(draw_context, context.mViewIndex, 0, context.mViews[0].mViewMatrix);
}

template class ModelSceneFx::OfxResMgr<OfxLensFlareRig, OfxLensFlareImpl>;
template class ModelSceneFx::OfxResMgr<OfxLargeLensFlareRig, OfxLargeLensFlareImpl>;

}  // namespace gsys
