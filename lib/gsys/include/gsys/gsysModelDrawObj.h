#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include <gsys/gsysModelDynamicEnvInfo.h>
#include <gsys/gsysModelViewInfo.h>
#include "KingSystem/Graphics/aglOcclusionQuerySphere3f.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class UniformBlock;
}

namespace agl::lght {
class LocalLightMapObj;
}

namespace sead {
class Heap;
}

namespace gsys {

/// One draw object that is bound to a gsys::Model.
///
/// A group of draw objects is allocated as one block by ModelDrawObj::initialize and destroyed
/// through ModelDrawObj::freeBuffer, so a draw object is never released on its own with `delete`.
class ModelDrawObj {
public:
    /// Describes how a group of draw objects should be created.
    struct CreateArg {
        CreateArg();

        u32 mNumViews;        // 0x00
        u32 mNumRenderViews;  // 0x04
        bool mUseDynamicEnv;  // 0x08
    };

    ModelDrawObj();
    virtual ~ModelDrawObj();

    static bool initialize(ModelDrawObj* objects, int count, const CreateArg& arg,
                           sead::Heap* heap);

    /// Updates the world matrix of the draw object and its occlusion query sphere.
    void updateMtx(const sead::Vector3f& position, float radius_scale,
                   const sead::Matrix34f& matrix);

    /// Releases the per-object buffers that were allocated for the draw object.
    static void freeBuffer(ModelDrawObj* object, int buffer_size);

    void setInstanceValue(float value);
    void setXluAlpha(float alpha);

    /// Sets the local light map object used for dynamic environment lighting.
    void setReferenceLocalLightMapObj(const agl::lght::LocalLightMapObj* obj);
    const agl::lght::LocalLightMapObj* getReferenceLocalLightMapObj() const;

    u16 mIndex;                                         // 0x08
    u8 mFlags;                                          // 0x0a
    u8 mViewIndex;                                      // 0x0b
    u8 mNumRenderViews;                                 // 0x0c
    u8 _0d[0x10 - 0x0d];                                // 0x0d
    u16 mRenderFlags;                                   // 0x10
    u16 mShapeIndex;                                    // 0x12
    u8 _14[0x18 - 0x14];                                // 0x14
    ModelViewInfo* mViewInfos;                          // 0x18
    agl::UniformBlock* mUniformBlock;                   // 0x20
    agl::cull::OcclusionQuerySphere3f mOcclusionQuery;  // 0x28
    sead::Matrix34f mMatrix;                            // 0xb0
    sead::Vector3f mScale;                              // 0xe0
    sead::Matrix34f mWorldMatrix;                       // 0xec
    u8 _11c[0x120 - 0x11c];                             // 0x11c
    void* mUserParam;                                   // 0x120
    ModelDynamicEnvInfo* mDynamicEnvInfo;               // 0x128
};
KSYS_CHECK_SIZE_NX150(ModelDrawObj, 0x130);
static_assert(offsetof(ModelDrawObj, mOcclusionQuery) == 0x28,
              "ModelDrawObj occlusion query offset mismatch");

}  // namespace gsys
