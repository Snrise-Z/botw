#include <gsys/gsysModelSceneFx.h>

#include <effect/aglFxDecalAoMgr.h>
#include <effect/aglFxNormalDrawer.h>
#include <effect/aglFxRadialBlur.h>
#include <heap/seadHeap.h>

#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"
#include "KingSystem/Graphics/aglFxOfxBase.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysOfxLensFlareRig.h"

namespace gsys {

ModelSceneFx::CreateArg::CreateArg() : mNumViews(1) {}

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

// NON_MATCHING: the compiler merges adjacent zero-initialisations into paired stores and schedules
// the buffer setup differently; the original emits individual stores. The logic is identical.
template <typename Rig, typename Impl>
void ModelSceneFx::OfxResMgr<Rig, Impl>::initialize(int num_objs, int num_hooks,
                                                    agl::env::EnvObjMgr* env_obj_mgr,
                                                    agl::fx::OccludedEffectMgr* ofx_mgr,
                                                    sead::Heap* heap) {
    mObjBuffer.allocBuffer(num_objs, heap);
    mFreeObjs.allocBuffer(num_objs, heap, sizeof(void*));
    mUsedObjs.allocBuffer(num_objs, heap, sizeof(void*));
    for (int i = 0; i < num_objs; ++i) {
        Obj* obj = &mObjBuffer[i];
        obj->mIndex = i;
        obj->mOfx = ofx_mgr->getOfx<Impl>(i);
        obj->mHook = nullptr;
        mFreeObjs.pushBack(obj);
        // The real Impl derives from agl::fx::OfxBase; the agl stub does not model that yet.
        auto* ofx = reinterpret_cast<agl::fx::OfxBase*>(obj->mOfx);
        ofx->setEnable(false);
        ofx->setEditable(false);
    }

    mHookBuffer.allocBuffer(num_hooks, heap);
    mFreeHooks.allocBuffer(num_hooks, heap, sizeof(void*));
    mUsedHooks.allocBuffer(num_hooks, heap, sizeof(void*));
    for (int i = 0; i < num_hooks; ++i) {
        Hook* hook = &mHookBuffer[i];
        hook->mRig = nullptr;
        hook->mObj = nullptr;
        hook->mModel = nullptr;
        hook->mState = -1;
        hook->mPrevState = 0;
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
        reinterpret_cast<agl::fx::OfxBase*>(obj->mOfx)->setEnable(false);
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
                reinterpret_cast<agl::fx::OfxBase*>(obj->mOfx)->setEnable(true);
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
            auto* ofx = reinterpret_cast<agl::fx::OfxBase*>(obj->mOfx);
            ofx->loadPresetByIndex(obj->mHook->mRig->getPresetIndex(), false);
            obj->mPresetIndex = obj->mHook->mRig->getPresetIndex();
        }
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

template class ModelSceneFx::OfxResMgr<OfxLensFlareRig, OfxLensFlareImpl>;
template class ModelSceneFx::OfxResMgr<OfxLargeLensFlareRig, OfxLargeLensFlareImpl>;

}  // namespace gsys
