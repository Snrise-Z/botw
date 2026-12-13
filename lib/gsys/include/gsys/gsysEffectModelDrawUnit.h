#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include <gsys/gsysModel.h>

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
class ModelResource;
class ModelScene;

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
    bool addInstance(EffectModelDrawMgr* mgr, u32 view, const sead::Matrix34f& matrix,
                     const sead::Vector3f& position, const agl::lght::LocalLightMapObj* light,
                     u16 instance_value);
    void pushBack(EffectModelDrawMgr* mgr);

    Model* mModel;             // 0x00
    void* mViewRefs;           // 0x08
    u16* mInstanceEntries;     // 0x10
    u32 mRefStride;            // 0x18
    u32 mNumViews;             // 0x1c
    u32 mNumInstances;         // 0x20
    u16* mViewInstanceCounts;  // 0x28
    void* mViewDrawStreams;    // 0x30
    u32 mFlags;                // 0x38
    void* mBuffer;             // 0x40
    u32 _48;                   // 0x48
    u32 _4c;                   // 0x4c
};

static_assert(sizeof(EffectModelDrawUnit) == 0x50, "EffectModelDrawUnit size mismatch");

}  // namespace gsys
