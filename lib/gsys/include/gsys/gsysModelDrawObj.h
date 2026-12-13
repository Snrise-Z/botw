#pragma once

#include <basis/seadTypes.h>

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

    void* mVtable;         // 0x00
    u8 _08[0x130 - 0x08];  // 0x08 (TODO: fill in once ModelDrawObj is decompiled)
};

}  // namespace gsys
