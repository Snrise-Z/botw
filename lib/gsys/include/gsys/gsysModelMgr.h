#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysIModelMgrCallback.h"

namespace gsys {

class G3dResModelEx;
class Model;
class ModelScene;
class ModelUnit;

/// Manages the models and model scenes that are registered for rendering.
class ModelMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelMgr)
public:
    ModelMgr();
    virtual ~ModelMgr();

    /// A node that holds one model of the manager.
    class ModelNode : public sead::hostio::Node {
    public:
        virtual ~ModelNode();

    private:
        sead::ListNode mListNode;  // 0x08
    };

    /// A node that holds one model name of the manager.
    class ModelNameNode {
    public:
        virtual ~ModelNameNode();
    };

    IModelMgrCallback* getCallback() const { return mCallback; }

    /// Returns the number of model scenes registered with the manager.
    s32 getModelSceneNum() const { return mModelScenes.size(); }

    /// Returns the model scene at the given index; the index must be valid.
    ModelScene* getModelScene(s32 index) const { return mModelScenes.unsafeAt(index); }

    void editAll();
    void editAll(const G3dResModelEx* model);

    void syncChangeResoruce();

    void rebindModelScene(const ModelScene* scene);

private:
    u32 mFlags = 0x5f;                         // 0x28
    u8 _2c[0x30 - 0x2c];                       // 0x2c
    sead::PtrArray<ModelScene> mModelScenes;   // 0x30
    sead::PtrArray<Model> mModels;             // 0x40
    sead::PtrArray<ModelUnit> mModelUnits;     // 0x50
    u64 _60 = 0;                               // 0x60
    IModelMgrCallback* mCallback = nullptr;    // 0x68
    GPUStressAnalyzer mGPUStressAnalyzer;      // 0x70
    sead::OffsetList<ModelNode> mModelNodes;   // 0xb0
    u32 mNumViews = 1;                         // 0xc8
    u32 mViewIndex = 0;                        // 0xcc
    sead::CriticalSection mModelListCS;        // 0xd0
    sead::CriticalSection mSceneListCS;        // 0x110
    sead::CriticalSection mModelCalcCS;        // 0x150
    sead::OffsetList<Model> mModelCalcList;    // 0x190
    sead::OffsetList<Model> mModelDrawList;    // 0x1a8
    sead::OffsetList<Model> mModelUpdateList;  // 0x1c0
    void* _1d8;                                // 0x1d8
    ModelNode mModelNode;                      // 0x1e0
    f32 mFrameScale = 100.0f;                  // 0x1f8
    u32 mNumRenderViews = 1;                   // 0x1fc
    u32 mModelCounter = 0;                     // 0x200
    u32 _204 = 0;                              // 0x204
};
KSYS_CHECK_SIZE_NX150(ModelMgr, 0x208);

}  // namespace gsys
