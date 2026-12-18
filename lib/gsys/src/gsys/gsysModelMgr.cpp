#include "gsys/gsysModelMgr.h"

#include <basis/seadNew.h>
#include <codec/seadHashCRC16.h>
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

void ModelMgr::createFFLTexturePerFrame(agl::DrawContext*) {}

f32 ModelMgr::getMeterScale() const {
    return agl::utl::DevTools::getMeterScale();
}

}  // namespace gsys
