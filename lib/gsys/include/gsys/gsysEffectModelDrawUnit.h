#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include <gsys/gsysModel.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
namespace lght {
class LocalLightMapObj;
}
}  // namespace agl

namespace gsys {

class EffectModelDrawMgr;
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
    /// view it belongs to.
    struct Instance {
        u16 mDrawObjIndex : 12;
        u16 mViewIndex : 4;
    };
    static_assert(sizeof(Instance) == 2, "Instance size mismatch");

    EffectModelDrawUnit() {
        mRefStride = 0;
        mNumInstances = 0;
        mBuffer = nullptr;
        mFlags = 0;
        mModel = nullptr;
        mViewRefs = nullptr;
        mViewInstanceCounts = nullptr;
        mViewDrawStreams = nullptr;
    }

    /// Releases all the resources that are owned by this unit.
    void destroy() {
        mFlags &= ~1u;
        if (mViewInstanceCounts)
            mViewInstanceCounts = nullptr;
        if (mViewDrawStreams)
            mViewDrawStreams = nullptr;
        if (mViewRefs)
            mViewRefs = nullptr;
        if (mInstanceEntries)
            mInstanceEntries = nullptr;
        if (mModel) {
            Model::destroy(mModel);
            mModel = nullptr;
        }
        if (mBuffer) {
            operator delete(mBuffer);
            mBuffer = nullptr;
        }
    }

    ~EffectModelDrawUnit() { destroy(); }

    bool initialize(const CreateArg& arg, sead::Heap* heap);
    bool createModel(const CreateArg& arg, sead::Heap* heap);
    bool addInstance(EffectModelDrawMgr* mgr, u32 view, const sead::Matrix34f& matrix,
                     const sead::Vector3f& position, const agl::lght::LocalLightMapObj* light,
                     u16 instance_value);
    void pushBack(EffectModelDrawMgr* mgr);

    Model* mModel;                 // 0x00
    ModelDrawObj** mViewRefs;      // 0x08
    Instance* mInstanceEntries;    // 0x10
    s32 mRefStride;                // 0x18
    u32 mNumViews;                 // 0x1c
    u32 mNumInstances;             // 0x20
    s16* mViewInstanceCounts;      // 0x28
    ModelUnit** mViewDrawStreams;  // 0x30
    u32 mFlags;                    // 0x38
    void* mBuffer;                 // 0x40
    s32 mModelMemorySize;          // 0x48
    s32 mBufferMemorySize;         // 0x4c
};

KSYS_CHECK_SIZE_NX150(EffectModelDrawUnit, 0x50);

}  // namespace gsys
