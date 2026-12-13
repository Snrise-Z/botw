#include "KingSystem/Effect/eftEffectModelData.h"

#include <gsys/gsysEffectModelDrawMgr.h>
#include <gsys/gsysG3dResModelEx.h>
#include <gsys/gsysModelResource.h>
#include <gsys/gsysModelScene.h>

#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Resource/resModelResource.h"

namespace ksys::eft {

s32 EffectModelData::decRefCnt() {
    System::instance()->debugLog("EffectModelData::decRefCnt() : [mRefCnt=%d -> %d] %s\n",
                                 mRefCount, mRefCount - 1, mName.cstr());
    if (mRefCount <= 0) {
        sead::FormatFixedSafeString<256> msg(
            "EffectModelData::addEffectModel[%s] エフェクトモデルの参照カウンタ[%d]が不正",
            mName.cstr(), mRefCount);
    }

    if (--mRefCount == 0) {
        gfx::System::instance()->getModelScene()->getEffectModelDrawMgr()->requestDeleteModel(
            mModelId);
        mDeleteRequested = true;
    }

    return mRefCount;
}

// NON_MATCHING: the compiler places the model name string and the maximum-model check in
// different stack slots and orders the loop tail differently, and it assigns the loop variables to
// different registers; the logic is identical.
bool EffectModelData::addEffectModel(sead::Heap* heap, const char* name,
                                     res::ModelResource* model_res) {
    gsys::ModelResource* gsys_model_res = model_res->getGsysModelResource();
    mNumModels = 0;

    const int model_count = gsys_model_res->getModelCount();
    for (int i = 0; i < model_count; ++i) {
        gsys::G3dResModelEx* model = gsys_model_res->getG3dResModelEx(i);
        sead::SafeString model_name(model->getName());
        if (model_name.findIndex("_Fxmdl") != -1) {
            sead::FixedSafeString<64>& model_entry = mModelNames[mNumModels];
            model_entry.copy(model_name);
            mModelPaths[mNumModels] = model_entry.cstr();
            ++mNumModels;
        } else if (model_name.findIndex("_EffectModel") != -1) {
            sead::FixedSafeString<64>& model_entry = mModelNames[mNumModels];
            model_entry.copy(model_name);
            mModelPaths[mNumModels] = model_entry.cstr();
            ++mNumModels;
        }

        if (mNumModels > 7) {
            sead::FormatFixedSafeString<128> msg("EffectModelData::addEffectModel[%s]",
                                                 mName.cstr());
            sead::FormatFixedSafeString<256> msg2("EffectModelData::addEffectModel[%s] "
                                                  "エフェクトモデルの最大登録数[%d]を超えている",
                                                  mName.cstr(), 8);
            break;
        }
    }

    if (mNumModels == 0)
        return false;

    mName.copy(name);
    mModelRes = model_res;

    gsys::ModelScene* scene = gfx::System::instance()->getModelScene();
    gsys::EffectModelDrawUnit::CreateArg arg;
    arg.mNumViews = scene->getNumViews();
    arg.mCreateFlags = 0x40;
    arg.mScene = scene;
    arg.mModelResource = gsys_model_res;
    arg.mModelNames = mModelPaths;
    arg.mNumModels = mNumModels;

    mModelId = scene->getEffectModelDrawMgr()->addModel(arg, heap);

    if (mModelId != -1) {
        res::ModelTextureBinding::CreateArg bind_arg;
        bind_arg.mHeap = heap;
        bind_arg.mModelResource = model_res;
        gsys::EffectModelDrawUnit* unit = &scene->getEffectModelDrawMgr()->getUnits()[mModelId];
        if (unit) {
            if (gsys::Model* model = unit->mModel)
                bind_arg.mModel = model;
        }
        bind_arg.mName = "EffectModelData";
        mTextureBinding.bind(bind_arg);
    }

    return true;
}

bool EffectModelData::finalize() {
    if (mRefCount != 0)
        return false;

    mTextureBinding.finalize();

    if (mModelId != -1) {
        gsys::ModelScene* scene = gfx::System::instance()->getModelScene();
        if (!scene->getEffectModelDrawMgr()->execDeleteModel(mModelId)) {
            sead::FormatFixedSafeString<128> msg("EffectModelData::finalize[%s]", mName.cstr());
            sead::FormatFixedSafeString<256> msg2(
                "EffectModelData::finalize[%s] エフェクトモデルの二重解放が発生", mName.cstr());
        }
    }

    mIsUsed = false;
    mDeleteRequested = false;
    return true;
}

}  // namespace ksys::eft
