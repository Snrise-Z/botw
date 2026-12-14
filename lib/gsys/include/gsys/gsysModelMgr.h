#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include "gsys/gsysIModelMgrCallback.h"

namespace gsys {

class G3dResModelEx;
class ModelScene;

/// Manages the models and model scenes that are registered for rendering.
///
/// Only the members that are needed by ModelUnit and the resource editor have been modelled so
/// far; the rest of the object is kept as raw storage.
class ModelMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelMgr)
public:
    ModelMgr() = default;
    virtual ~ModelMgr();

    /// A node that holds one model of the manager.
    class ModelNode : public sead::hostio::Node {
    public:
        virtual ~ModelNode();

    private:
        void* _08;  // 0x08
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

    void editAll(const G3dResModelEx* model);

private:
    // The singleton disposer buffer follows the hostio::Node base; skip the remaining bytes up to
    // the scene array.
    u8 _28[0x30 - 0x28];                      // 0x28
    sead::PtrArray<ModelScene> mModelScenes;  // 0x30
    u8 _40[0x28];                             // 0x40
    IModelMgrCallback* mCallback;             // 0x68
};

}  // namespace gsys
