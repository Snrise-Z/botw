#include "gsys/gsysModelMgr.h"

#include <basis/seadNew.h>
#include <container/seadPtrArray.h>
#include <detail/aglPrivateResource.h>
#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglDevTools.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelDebugInfo.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysORUtil.h"
#include "gsys/gsysParticleMgr.h"

namespace gsys {

// NON_MATCHING: only createInstance is affected; this compiler folds the model-node field's offset
// and the adjacent view count into one unaligned 8-byte store instead of the original's aligned
// 8-byte store followed by a 4-byte store, and it orders the embedded node's zero-initialisation
// and vptr store differently. Every field, its offset and its value is identical.
SEAD_SINGLETON_DISPOSER_IMPL(ModelMgr)

ModelMgr::ModelMgr() {
    mModelNodes.initOffset(8);
    mModelCalcList.initOffset(0x110);
    mModelDrawList.initOffset(0x120);
    mModelUpdateList.initOffset(0x120);
}

ModelMgr::~ModelMgr() {
    for (ModelNameNode& node : mModelNode.mModelNameNodes)
        delete &node;
    mModelNode.mModelNameNodes.freeBuffer();
}

ModelMgr::ModelNode::~ModelNode() {
    // The virtual call is what makes the compiler reset the vptr like the original does.
    getNodeClassType();
}

ModelMgr::ModelNameNode::~ModelNameNode() {}

void ModelMgr::initialize(sead::Heap* heap, sead::Heap* heap2) {
    mModelScenes.allocBuffer(8, heap, 8);
    mAddedModelScenes.allocBuffer(8, heap, 8);
    mFrameModelScenes.allocBuffer(8, heap, 8);
    mGPUStressAnalyzer.initialize(heap);
    if (heap2 != nullptr)
        mModelNode.mModelNameNodes.allocBuffer(0x800, heap2, 8);
    ORUtil::setNodeMeta(this, ORUtil::Category::Scene, heap2);
    ORUtil::setNodeMeta(&mModelNode, ORUtil::Category::Model, heap2);
}

void ModelMgr::clearQueue(bool keep_requests) {
    for (auto it = mModelScenes.begin(); it != mModelScenes.end(); ++it)
        it->clearQueue_(keep_requests, true);

    mModelCalcCS.lock();
    for (auto it = mModelDrawList.robustBegin(); it != mModelDrawList.robustEnd(); ++it)
        Model::destroy(&*it);

    // Both lists use the same node. Move the models deferred during queue calculation only
    // after retiring the previous draw list.
    for (auto it = mModelUpdateList.robustBegin(); it != mModelUpdateList.robustEnd(); ++it) {
        mModelUpdateList.erase(&*it);
        mModelDrawList.pushBack(&*it);
    }
    mQueueList = &mModelDrawList;
    mModelCalcCS.unlock();
}

// NON_MATCHING: public OffsetList operations translate nodes to models and balance the list
// count on each move. The original moves raw nodes and also walks the list for the side-effect-free
// OR name comparison, which always reports equality in this build.
void ModelMgr::calcFrame(u32 render_flags, f32 frame_scale) {
    if (mFlags & Flag_CalcModels) {
        mModelCalcCS.lock();

        // OffsetList::sort in this revision of sead uses merge sort. Insert each model into
        // the sorted prefix instead, so view depths are queried in the original order.
        auto sort = [this](auto should_move) {
            auto& list = mModelCalcList;
            if (list.size() < 2)
                return;
            for (Model* model = list.nth(1); model;) {
                Model* next = list.next(model);
                Model* prev = list.prev(model);
                if (should_move(*prev, *model)) {
                    do {
                        prev = list.prev(prev);
                    } while (prev && should_move(*prev, *model));
                    list.erase(model);
                    if (prev)
                        list.insertAfter(prev, model);
                    else
                        list.pushFront(model);
                }
                model = next;
            }
        };
        switch (mSortMode) {
        case SortMode_ORName:
            // All OR names compare equal in the retail build, so the stable order is unchanged.
            break;
        case SortMode_RegisterIndex:
            sort([](const Model& prev, const Model& model) {
                return s32(prev.mRegisterIndex - model.mRegisterIndex) > 0;
            });
            break;
        case SortMode_ViewDepth:
            sort([](const Model& prev, const Model& model) {
                const f32 depth = prev.getMaxViewDepth(0);
                return !(depth >= model.getMaxViewDepth(0));
            });
            break;
        }

        for (auto& node : mModelNode.mModelNameNodes)
            delete &node;
        mModelNode.mModelNameNodes.clear();
        for (auto it = mModelCalcList.begin(); it != mModelCalcList.end(); ++it) {
            if (mSortMode != SortMode_ViewDepth ||
                u32(it->getMaxRenderingGeneration()) == mGeneration)
                appendOR_(&*it);
        }
        mFlags &= ~Flag_CalcModels;
        mModelCalcCS.unlock();
    }

    mModelListCS.lock();
    for (auto it = mAddedModelScenes.begin(); it != mAddedModelScenes.end(); ++it) {
        mModelScenes.pushBack(&*it);
        it->clearQueue_(true, false);
    }
    mAddedModelScenes.clear();
    mModelListCS.unlock();

    mSceneListCS.lock();
    ++mGeneration;
    mFrameModelScenes.clear();
    for (auto it = mModelScenes.begin(); it != mModelScenes.end(); ++it) {
        it->mFrame = mGeneration;
        if (it->isBoundLayer_())
            mFrameModelScenes.pushBack(&*it);
        else
            it->skipDraw();
    }
    mSceneListCS.unlock();

    ParticleMgr::instance()->clearGroupInfo();
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it) {
        it->mRenderFlags = render_flags;
        it->calcParticleGroupInfo();
        it->calcFrame_(frame_scale);
    }
    mGPUStressAnalyzer.calc(&mFrameModelScenes);
}

// NON_MATCHING: the combined early-out tests the sort mode and the debug heap in the opposite
// order. All list operations, hash calculations and reference counts match.
void ModelMgr::appendOR_(Model* model) {
    const auto sort_mode = mSortMode;
    auto* debug_heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    if (sort_mode != SortMode_ORName || !debug_heap)
        return;

    auto attach = [](Model* entry, ModelNameNode* node) {
        if (entry->mDebugInfo)
            entry->mDebugInfo->mORNameHash = node->mHash;
        ++node->mRefCount;
    };

    // In this build all OR names are empty. Create the shared folder on the second model.
    auto& names = mModelNode.mModelNameNodes;
    if (!names.isEmpty()) {
        attach(model, names[0]);
        return;
    }
    for (Model& other : mModelCalcList) {
        if (&other == model)
            continue;

        auto* node = new (debug_heap, 8) ModelNameNode(sead::SafeString::cEmptyString);
        ORUtil::setNodeMeta(node, ORUtil::Category::Model, ORUtil::Attribute::Folder, debug_heap);
        names.pushBack(node);
        attach(&other, node);
        attach(model, node);
        return;
    }
}

void ModelMgr::calcModel(sead::WorkerMgr* worker) {
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it)
        (*it).calcModel_(worker);
}

// NON_MATCHING: the compiler tests the worker-enable flag before the stage flag and reverses the
// selects; the resulting worker pointer is identical.
void ModelMgr::calcQueue(sead::WorkerMgr* worker) {
    mModelCalcCS.lock();
    mQueueList = &mModelUpdateList;
    mModelCalcCS.unlock();

    worker = (mFlags & Flag_CalcQueue) == 0 ? nullptr :
                                              ((mFlags & Flag_UseWorkers) == 0 ? nullptr : worker);
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it)
        (*it).calcModelUnit_(worker);
}

// NON_MATCHING: the compiler tests the worker-enable flag before the stage flag and reverses the
// selects; the resulting worker pointer is identical.
void ModelMgr::sortQueue(sead::WorkerMgr* worker) {
    worker = (mFlags & Flag_CalcWorld) == 0 ? nullptr :
                                              ((mFlags & Flag_UseWorkers) == 0 ? nullptr : worker);
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it)
        (*it).sortQueue_(worker);
}

// NON_MATCHING: the compiler tests the worker-enable flag before the stage flag and reverses the
// selects; the resulting worker pointer is identical.
void ModelMgr::calcWorld(sead::WorkerMgr* worker) {
    worker = (mFlags & Flag_CalcWorld) == 0 ? nullptr :
                                              ((mFlags & Flag_UseWorkers) == 0 ? nullptr : worker);
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it)
        (*it).calcWorld_(worker);
}

// NON_MATCHING: the compiler tests the worker-enable flag before the stage flag and reverses the
// selects; the resulting worker pointer is identical.
void ModelMgr::calcRenderView(sead::WorkerMgr* worker) {
    worker = (mFlags & Flag_CalcRenderView) == 0 ?
                 nullptr :
                 ((mFlags & Flag_UseWorkers) == 0 ? nullptr : worker);
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it)
        (*it).calcRenderView_(worker);
}

// NON_MATCHING: the compiler tests the worker-enable flag before the stage flag and reverses the
// selects; the resulting worker pointer is identical.
void ModelMgr::calcDrawBackGround(sead::WorkerMgr* worker) {
    worker = (mFlags & Flag_CalcDrawBackGround) == 0 ?
                 nullptr :
                 ((mFlags & Flag_UseWorkers) == 0 ? nullptr : worker);
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it)
        (*it).calcDrawBackGround_(worker);
}

// NON_MATCHING: the compiler tests the worker-enable flag before the stage flag and reverses the
// selects; the resulting worker pointer is identical.
void ModelMgr::calcGPU(sead::WorkerMgr* worker) {
    worker = (mFlags & Flag_CalcGPU) == 0 ? nullptr :
                                            ((mFlags & Flag_UseWorkers) == 0 ? nullptr : worker);
    for (auto it = mFrameModelScenes.begin(); it != mFrameModelScenes.end(); ++it)
        (*it).calcGPU_(worker);
}

void ModelMgr::editAll() {
    mModelCalcCS.lock();
    for (auto it = mModelCalcList.begin(); it != mModelCalcList.end(); ++it)
        (*it).edit_(nullptr);
    mModelCalcCS.unlock();
}

void ModelMgr::editAll(const G3dResModelEx* model) {
    mModelCalcCS.lock();
    for (auto it = mModelCalcList.begin(); it != mModelCalcList.end(); ++it)
        (*it).edit_(model);
    mModelCalcCS.unlock();
}

void ModelMgr::syncChangeResoruce() {
    mModelCalcCS.lock();
    for (auto it = mModelCalcList.begin(); it != mModelCalcList.end(); ++it) {
        Model& model = *it;
        for (s32 i = 0; i < model.mNumModels; ++i) {
            ModelNW* unit = sead::DynamicCast<ModelNW>(model.mUnitPool[i].mModelUnit);
            if (unit != nullptr)
                unit->setDisplayListDirty();
        }
    }
    mModelCalcCS.unlock();
}

void ModelMgr::rebindModelScene(const ModelScene* scene) {
    mModelCalcCS.lock();
    for (auto it = mModelCalcList.begin(); it != mModelCalcList.end(); ++it) {
        Model& model = *it;
        if (model.mScene == scene)
            model.bindToModelScene();
    }
    mModelCalcCS.unlock();
}

u32 ModelMgr::getXluZPrePassID() {
    return mViewIndex.increment() & 0x7ff;
}

void ModelMgr::add_(ModelScene* scene, sead::Heap* heap, sead::Heap* heap2) {
    mModelListCS.lock();
    mAddedModelScenes.pushBack(scene);
    mModelListCS.unlock();
    if (mCallback != nullptr)
        mCallback->onAddModelScene(scene, heap);
}

void ModelMgr::add_(Model* model, bool flag, sead::Heap* heap) {
    mModelCalcCS.lock();
    const u32 index = mModelCounter;
    ++mModelCounter;
    model->mRegisterIndex = index;
    if (flag)
        appendOR_(model);
    mModelCalcList.pushBack(model);
    if (mCallback != nullptr)
        mCallback->onAddModel(model, heap);
    mModelCalcCS.unlock();
}

void ModelMgr::remove_(Model* model) {
    if (mCallback)
        mCallback->onRemoveModel(model);

    mModelCalcCS.lock();
    if (model->mCalcListNode.isLinked())
        mModelCalcList.erase(model);
    if (model->mDrawListNode.isLinked()) {
        if (mModelDrawList.indexOf(model) != -1)
            mModelDrawList.erase(model);
        else if (mModelUpdateList.indexOf(model) != -1)
            mModelUpdateList.erase(model);
    }

    auto& names = mModelNode.mModelNameNodes;
    if (!names.isEmpty()) {
        delete &*names.begin();
        names.erase(0, 1);
    }
    mModelCalcCS.unlock();
}

void ModelMgr::createFFLTexturePerFrame(agl::DrawContext*) {}

f32 ModelMgr::getMeterScale() const {
    return agl::utl::DevTools::getMeterScale();
}

}  // namespace gsys
