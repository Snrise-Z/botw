#include "KingSystem/ActorSystem/actFarActorMerge.h"

#include <gsys/gsysModel.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resModelResource.h"
#include "KingSystem/Resource/resResource.h"

namespace ksys::act {

FarActorMerge::FarActorMerge() = default;

FarActorMerge::~FarActorMerge() {
    cleanup();
}

void FarActorMerge::cleanup() {
    if (!(mFlags & Flag_Loaded))
        return;

    if (!mPlacementTable)
        return;

    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries[i];
        if (entry.mState != State::Loaded)
            continue;

        entry.mBinding.finalize();
        gsys::Model::destroy(entry.mModel);
        entry.mModel = nullptr;
    }

    mEntries.freeBuffer();
    mRes.requestUnload2();
    mPlacementTable = nullptr;
    mPlacementEntries = nullptr;
}

void FarActorMerge::setMapType(const sead::SafeString& map_type, sead::Heap* heap) {}

// NON_MATCHING: the operations are identical, but this build builds the identity matrix in a
// different place, assigns temporaries to different stack slots (so the frame is laid out
// differently) and schedules the loads, stores and register moves in a different order.
void FarActorMerge::loadModels() {
    if (!(mFlags & Flag_Loaded))
        return;

    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries[i];
        if (entry.mState != State::Empty)
            continue;

        res::LoadRequest req;
        req.mRequester = "FarActorMerge";

        const s32 name_table_offset = *reinterpret_cast<const s32*>(mPlacementTable + 0xc);
        const char* bfres_name = reinterpret_cast<const char*>(mPlacementTable + name_table_offset +
                                                               entry.mSource->mBfresNameOffset);

        sead::FormatFixedSafeString<128> path("Model/%s.bfres", bfres_name);

        if (sead::DynamicCast<res::Resource>(entry.mRes.load(path, &req, nullptr)) == nullptr)
            continue;

        gsys::Model::CreateArg create_arg;
        create_arg.mModelUnitNum = 0x10;
        create_arg.mNumViews = 0x3;

        res::ModelResource* model_res = entry.mRes.getModelRes();
        const char* model_name = reinterpret_cast<const char*>(mPlacementTable + name_table_offset +
                                                               entry.mSource->mModelNameOffset);
        const char* names[1] = {model_name};
        gsys::Model* model = gsys::Model::create(
            model_res->getGsysModelResource(), names, 1, sead::SafeString(model_name), create_arg,
            map::PlacementMgr::instance()->mDynamicHeap, nullptr);
        entry.mModel = model;

        model->bind(gfx::System::instance()->getModelSceneAt(0));

        sead::Matrix34f mtx;
        mtx.makeT(entry.mSource->mTranslate);
        model->setMtxNoUpdate(mtx);
        model->updateWorldMatrix();

        res::ModelTextureBinding::CreateArg bind_arg;
        bind_arg.mHeap = map::PlacementMgr::instance()->mDynamicHeap;
        bind_arg.mModelResource = model_res;
        bind_arg.mModel = model;
        entry.mBinding.bind(bind_arg);

        entry.mState = State::Loaded;
        mLoadedMask |= 1u << i;
    }
}

// NON_MATCHING: only register allocation differs; the loaded mask is held in a different
// register around the shift that tests the entry bit.
void FarActorMerge::requestDraw() {
    if ((mFlags & Flag_All) != Flag_All)
        return;

    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries[i];
        if (entry.mState != State::Empty && (mLoadedMask & (1u << i)))
            entry.mModel->requestDraw();
    }
}

// NON_MATCHING: only register allocation and the shape of the loop's exit branch differ; the
// binary search and its "found" test compute the same result.
bool FarActorMerge::isActorMerged(s32 hash) const {
    if ((mFlags & Flag_All) != Flag_All)
        return false;

    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries[i];
        if (entry.mState != State::Loaded || !(mLoadedMask & (1u << i)))
            continue;

        const s32 num_hashes = entry.mSource->mNumHashes;
        const s32* hashes = entry.mHashes;

        s32 a = 0;
        s32 b = num_hashes - 1;
        while (a < b) {
            const s32 m = (a + b) / 2;
            const s32 c = hashes[m] - hash;
            if (c == 0) {
                a = m;
                break;
            }
            if (c < 0)
                a = m + 1;
            else
                b = m;
        }

        if (hashes[a] == hash)
            return true;
    }

    return false;
}

}  // namespace ksys::act
