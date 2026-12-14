#include <gsys/gsysModelSceneFx.h>

#include <heap/seadHeap.h>

#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"
#include "gsys/gsysOfxLargeLensFlareImpl.h"
#include "gsys/gsysOfxLargeLensFlareRig.h"

namespace gsys {

ModelSceneFx::CreateArg::CreateArg() : mNumViews(1) {}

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
        obj->mOfx->setEnable(false);
        obj->mOfx->setEditable(false);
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
            obj->mOfx->loadPresetByIndex(obj->mHook->mRig->getPresetIndex(), false);
            obj->mPresetIndex = obj->mHook->mRig->getPresetIndex();
        }
    }
}

template class ModelSceneFx::OfxResMgr<OfxLargeLensFlareRig, OfxLargeLensFlareImpl>;

}  // namespace gsys
