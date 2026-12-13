#include "KingSystem/Effect/eftEffectModelMgr.h"

#include <cstring>

#include <gsys/gsysModelResource.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Resource/resModelResource.h"
#include "KingSystem/System/StageInfo.h"

namespace ksys::eft {

// NON_MATCHING: the compiler emits two copies of the mutex unlock/return sequence instead of
// sharing one block like the original, and widens the free-size comparison; the logic is identical.
EffectModelData* EffectModelMgr::entry(sead::Heap* heap, act::Actor* actor,
                                       res::ModelResource* model_res, const char* name) {
    const char* actor_name = actor ? actor->getName().cstr() : "clusteredRenderer";

    gsys::ModelResource* gsys_model_res = model_res->getGsysModelResource();
    const int model_count = gsys_model_res->getModelCount();
    if (model_count == 0)
        return nullptr;

    int num_effect_models = 0;
    for (int i = 0; i < model_count; ++i) {
        gsys::G3dResModelEx* model = gsys_model_res->getG3dResModelEx(i);
        sead::SafeString model_name(model->getName());
        bool is_effect_model = model_name.findIndex("_Fxmdl") != -1;
        if (!is_effect_model)
            is_effect_model = model_name.findIndex("_EffectModel") != -1;
        num_effect_models += is_effect_model;
    }

    if (num_effect_models == 0)
        return nullptr;

    if (static_cast<u16>(heap->getFreeSize() >> 16) <= 2) {
        sead::FormatFixedSafeString<128> msg("EffectModelMgr::entry[%s]", actor_name);
        sead::FormatFixedSafeString<256> msg2("EffectModelMgr::entry[%s] メモリ不足で失敗",
                                              actor_name);
        const sead::SafeString& map_type = StageInfo::getCurrentMapType();
        if (map_type == "GameTestField" || map_type == "GameTestDungeon") {
            System::instance()->debugLog("%s\n", msg2.cstr());
        }
        return nullptr;
    }

    mMutex2.lock();
    mMutex.lock();

    for (u32 i = 0; i < 64; ++i) {
        EffectModelData& data = mModels[i];
        if (!data.mIsUsed)
            continue;
        if (strcmp(data.mName.cstr(), name) != 0)
            continue;
        if (data.mModelRes != model_res)
            continue;

        ++data.mRefCount;
        mMutex.unlock();

        if (data.mModelRes != model_res) {
            sead::FormatFixedSafeString<128> msg("EffectModelMgr::entry[%s]", actor_name);
            sead::FormatFixedSafeString<256> msg2(
                "EffectModelMgr::entry[%s] "
                "登録済みのリソースとは違うリソースポインタが渡された[res:%s: %p != %p]",
                actor_name, name, model_res, data.mModelRes);
            mMutex2.unlock();
            return nullptr;
        }

        if (mDebugEnabled)
            System::instance()->debugLog(
                "EffectModelMgr::entry() : [res:%s:%p][actor:%s:%p](ref=%d).\n", name, model_res,
                actor_name, actor, data.mRefCount);

        mMutex2.unlock();
        return &data;
    }

    mMutex.unlock();
    mMutex.lock();

    for (size_t i = 0; i < 64; ++i) {
        EffectModelData& data = mModels[i];
        if (data.mIsUsed || data.mRefCount != 0)
            continue;

        data.mRefCount = 1;
        mMutex.unlock();
        mMutex.lock();

        bool success = true;
        if (!data.addEffectModel(heap, name, model_res)) {
            --data.mRefCount;
            success = false;
        }
        data.mDeleteRequested = false;
        data.mIsUsed = success;
        mMutex.unlock();

        if (!success) {
            if (mDebugEnabled)
                System::instance()->debugLog(
                    "EffectModelMgr::entry() : [res:%s:%p][actor:%s:%p] initialize failed.\n", name,
                    model_res, actor_name, actor);
            mMutex2.unlock();
            return nullptr;
        }

        if (mDebugEnabled)
            System::instance()->debugLog(
                "EffectModelMgr::entry() : [res:%s:%p][actor:%s:%p] entry ok(ref=%d)\n", name,
                model_res, actor_name, actor, data.mRefCount);

        mMutex2.unlock();
        return &data;
    }

    mMutex.unlock();
    sead::FormatFixedSafeString<128> msg("EffectModelMgr::entry[%s]", actor_name);
    sead::FormatFixedSafeString<256> msg2(
        "EffectModelMgr::entry[%s] モデルリソースの確保に失敗[res:%s: %p]", actor_name, name,
        model_res);
    mMutex2.unlock();
    return nullptr;
}

bool EffectModelMgr::requestDeleteModel(act::Actor* actor, EffectModelData* data) {
    if (!data)
        return false;

    mMutex.lock();
    data->decRefCnt();
    mMutex.unlock();

    if (mDebugEnabled) {
        System::instance()->debugLog(
            "EffectModelMgr::requestDeleteModel() : [res:%s:%p][actor:%s:%p](ref=%d)\n",
            data->mName.cstr(), data->mModelRes,
            actor ? actor->getName().cstr() : "clusterdRenderer", actor, data->mRefCount);
    }

    return true;
}

bool EffectModelMgr::release(act::Actor* actor, EffectModelData* data) {
    if (!data)
        return false;

    if (mDebugEnabled) {
        System::instance()->debugLog(
            "EffectModelMgr::release() : [res:%s][actor:%s:%p](ref=%d)\n", data->mName.cstr(),
            actor ? actor->getName().cstr() : "clusterdRenderer", actor, data->mRefCount);
    }

    mMutex.lock();
    data->finalize();
    mMutex.unlock();

    return true;
}

void EffectModelMgr::drawDebugInfo() {
    mMutex.lock();
    mMutex.unlock();
}

}  // namespace ksys::eft
