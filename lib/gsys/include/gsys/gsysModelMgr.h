#pragma once

#include <basis/seadTypes.h>
#include <codec/seadHashCRC16.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysIModelMgrCallback.h"

namespace agl {
class DrawContext;
}

namespace sead {
class Heap;
class WorkerMgr;
}  // namespace sead

namespace gsys {

class G3dResModelEx;
class IModelShaderCallback;
class Model;
class ModelScene;
class ModelUnit;
class ParticleMgr;

/// Manages the models and model scenes that are registered for rendering.
class ModelMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelMgr)
public:
    /// Bits of mFlags.
    enum Flag {
        /// Workers are handed down to the scenes; when clear, every step runs on the main thread.
        Flag_UseWorkers = 1 << 0,
        /// Enables the queue sort and the world-matrix step.
        Flag_CalcWorld = 1 << 1,
        /// Enables the model-unit queue calculation.
        Flag_CalcQueue = 1 << 2,
        /// Enables the render-view calculation.
        Flag_CalcRenderView = 1 << 3,
        /// Enables the background draw calculation.
        Flag_CalcDrawBackGround = 1 << 4,
        /// Enables the GPU calculation.
        Flag_CalcGPU = 1 << 6,
        /// Set when the model list has to be sorted and its OR names rebuilt.
        Flag_CalcModels = 1 << 8,
    };

    ModelMgr();
    virtual ~ModelMgr();

    /// A node that holds one model name of the manager.
    class ModelNameNode : public sead::hostio::Node {
    public:
        explicit ModelNameNode(sead::SafeString name)
            : mRefCount(0), mHash(sead::HashCRC16::calcStringHash(name.cstr())) {}
        virtual ~ModelNameNode();

        s32 mRefCount;  // 0x08
        u16 mHash;      // 0x0c
        u8 _0e[2];      // 0x0e
    };
    KSYS_CHECK_SIZE_NX150(ModelNameNode, 0x10);

    /// A node that holds the model name nodes of the manager.
    class ModelNode : public sead::hostio::Node {
    public:
        virtual ~ModelNode();

        sead::PtrArray<ModelNameNode> mModelNameNodes;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(ModelNode, 0x18);

    IModelMgrCallback* getCallback() const { return mCallback; }
    IModelShaderCallback* getShaderCallback() const { return mShaderCallback; }

    /// Returns the number of model scenes registered with the manager.
    s32 getModelSceneNum() const { return mModelScenes.size(); }

    /// Returns the model scene at the given index; the index must be valid.
    ModelScene* getModelScene(s32 index) const { return mModelScenes.unsafeAt(index); }

    void initialize(sead::Heap* heap, sead::Heap* heap2);
    void clearQueue(bool keep_requests);
    void calcFrame(u32 render_flags, f32 frame_scale);

    void calcModel(sead::WorkerMgr* worker);
    void calcQueue(sead::WorkerMgr* worker);
    void sortQueue(sead::WorkerMgr* worker);
    void calcWorld(sead::WorkerMgr* worker);
    void calcRenderView(sead::WorkerMgr* worker);
    void calcDrawBackGround(sead::WorkerMgr* worker);
    void calcGPU(sead::WorkerMgr* worker);

    void editAll();
    void editAll(const G3dResModelEx* model);

    void syncChangeResoruce();

    void rebindModelScene(const ModelScene* scene);

    u32 getXluZPrePassID();

    void add_(ModelScene* scene, sead::Heap* heap, sead::Heap* heap2);
    void remove_(ModelScene* scene);

    void add_(Model* model, bool flag, sead::Heap* heap);
    void remove_(Model* model);

    void createFFLTexturePerFrame(agl::DrawContext* draw_context);
    f32 getMeterScale() const;

private:
    friend class ModelRig;
    friend class ParticleMgr;

    enum SortMode : u32 {
        SortMode_ORName,
        SortMode_RegisterIndex,
        SortMode_ViewDepth,
    };

    void appendOR_(Model* model);

    sead::WorkerMgr* getWorker(sead::WorkerMgr* worker, Flag flag) const {
        if ((mFlags & flag) == 0)
            return nullptr;
        if ((mFlags & Flag_UseWorkers) == 0)
            return nullptr;
        return worker;
    }

    u32 mFlags = 0x5f;                                // 0x28
    u8 _2c[0x30 - 0x2c];                              // 0x2c
    sead::PtrArray<ModelScene> mModelScenes;          // 0x30
    sead::PtrArray<ModelScene> mAddedModelScenes;     // 0x40
    sead::PtrArray<ModelScene> mFrameModelScenes;     // 0x50
    IModelShaderCallback* mShaderCallback = nullptr;  // 0x60
    IModelMgrCallback* mCallback = nullptr;           // 0x68
    GPUStressAnalyzer mGPUStressAnalyzer;             // 0x70
    sead::OffsetList<ModelNode> mModelNodes;          // 0xb0
    u32 mNumViews = 1;                                // 0xc8
    sead::Atomic<u32> mViewIndex = 0;                 // 0xcc
    sead::CriticalSection mModelListCS;               // 0xd0
    sead::CriticalSection mSceneListCS;               // 0x110
    sead::CriticalSection mModelCalcCS;               // 0x150
    sead::OffsetList<Model> mModelCalcList;           // 0x190
    sead::OffsetList<Model> mModelDrawList;           // 0x1a8
    sead::OffsetList<Model> mModelUpdateList;         // 0x1c0
    sead::ListImpl* mQueueList = nullptr;             // 0x1d8
    ModelNode mModelNode;                             // 0x1e0
    f32 mFrameScale = 100.0f;                         // 0x1f8
    SortMode mSortMode = SortMode_RegisterIndex;      // 0x1fc
    u32 mModelCounter = 0;                            // 0x200
    u32 mGeneration = 0;                              // 0x204
};
KSYS_CHECK_SIZE_NX150(ModelMgr, 0x208);

}  // namespace gsys
