#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::lght {
class LocalLightMapObj;
}

namespace gsys {

class EffectModelDrawMgr;
class Model;
class ModelDrawObj;
class ModelResource;
class ModelScene;
class ModelUnit;

/// A single effect model that can be drawn by an EffectModelDrawMgr.
class EffectModelDrawUnit {
public:
    /// Describes the model and the resource it should be created from.
    struct CreateArg {
        u32 mNumViews;                  // 0x00
        u32 mCreateFlags;               // 0x04
        ModelScene* mScene;             // 0x08
        ModelResource* mModelResource;  // 0x10
        const char** mModelNames;       // 0x18
        s32 mNumModels;                 // 0x20
    };

    /// One instance that was added to the unit: the draw object that was allocated for it and the
    /// model it belongs to.
    struct Instance {
        u16 mDrawObjIndex : 12;
        u16 mModelIndex : 4;
    };
    static_assert(sizeof(Instance) == 2, "Instance size mismatch");

    bool initialize(const CreateArg& arg, sead::Heap* heap);
    bool createModel(const CreateArg& arg, sead::Heap* heap);
    bool addInstance(EffectModelDrawMgr* mgr, u32 model_index, const sead::Matrix34f& mtx,
                     const sead::Vector3f& scale, const agl::lght::LocalLightMapObj* light,
                     u16 shape_index);
    void pushBack(EffectModelDrawMgr* mgr);

    Model* mModel;  // 0x00

private:
    ModelDrawObj** mDrawObjs;   // 0x08
    Instance* mInstances;       // 0x10
    s32 mMaxInstancesPerModel;  // 0x18
    s32 mNumModels;             // 0x1c
    s32 mNumInstances;          // 0x20
    s16* mInstanceCounts;       // 0x28
    ModelUnit** mModelUnits;    // 0x30
    u32 mFlags;                 // 0x38
    void* mBuffer;              // 0x40
    s32 mModelMemorySize;       // 0x48
    s32 mBufferMemorySize;      // 0x4c
};

KSYS_CHECK_SIZE_NX150(EffectModelDrawUnit, 0x50);

}  // namespace gsys
