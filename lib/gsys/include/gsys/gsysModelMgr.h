#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include "gsys/gsysIModelMgrCallback.h"

namespace gsys {

class G3dResModelEx;
class ModelScene;

/// Manages the models and model scenes that are registered for rendering.
///
/// Only the members that are needed by ModelUnit and the resource editor have been modelled so
/// far; the head of the object is kept as raw storage because the hostio::Node base subobject has
/// not been laid out.
class ModelMgr {
    SEAD_SINGLETON_DISPOSER(ModelMgr)
public:
    IModelMgrCallback* getCallback() const { return mCallback; }

    /// Returns the number of model scenes registered with the manager.
    s32 getModelSceneNum() const { return mModelScenes.size(); }

    /// Returns the model scene at the given index; the index must be valid.
    ModelScene* getModelScene(s32 index) const { return mModelScenes.unsafeAt(index); }

    void editAll(const G3dResModelEx* model);

private:
    // The singleton disposer buffer is laid out at the start of the class by
    // SEAD_SINGLETON_DISPOSER, so skip the remaining bytes up to the scene array.
    u8 _00[0x10];                             // 0x20
    sead::PtrArray<ModelScene> mModelScenes;  // 0x30
    u8 _40[0x28];                             // 0x40
    IModelMgrCallback* mCallback;             // 0x68
};

}  // namespace gsys
