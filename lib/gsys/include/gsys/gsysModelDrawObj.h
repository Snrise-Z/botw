#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace agl::lght {
class LocalLightMapObj;
}

namespace sead {
class Heap;
}

namespace gsys {

/// One draw object that is bound to a gsys::Model.
///
/// Note: the virtual destructor is intentionally left out of this declaration. The draw objects are
/// never destroyed through a `delete[]`; ModelDrawObj::freeBuffer does that explicitly, and
/// omitting the destructor keeps `new ModelDrawObj[n]` from emitting an array cookie.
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

    static void initialize(ModelDrawObj* objects, int count, const CreateArg& arg,
                           sead::Heap* heap);

    /// Releases the per-object buffers that were allocated for the draw object.
    static void freeBuffer(ModelDrawObj* object, int buffer_size);

    /// Sets the local light map object used for dynamic environment lighting.
    void setReferenceLocalLightMapObj(const agl::lght::LocalLightMapObj* obj);

    void* mVtable;             // 0x00
    u16 _08;                   // 0x08
    u8 mFlags;                 // 0x0a
    u8 _0b;                    // 0x0b
    u8 _0c;                    // 0x0c
    u8 _0d[0x10 - 0x0d];       // 0x0d
    u16 _10;                   // 0x10
    u16 mShapeIndex;           // 0x12
    u8 _14[0x18 - 0x14];       // 0x14
    void* _18;                 // 0x18
    u8 _20[0x28 - 0x20];       // 0x20
    u8 _28[0xa0 - 0x28];       // 0x28
    sead::Vector3f mPosition;  // 0xa0
    f32 _ac;                   // 0xac
    sead::Matrix34f mMatrix;   // 0xb0
    sead::Vector3f mScale;     // 0xe0
    sead::Matrix34f _ec;       // 0xec
    u8 _120[0x130 - 0x120];    // 0x120
};

static_assert(sizeof(ModelDrawObj) == 0x130, "ModelDrawObj size mismatch");

}  // namespace gsys
