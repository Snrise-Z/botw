#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {
class Model;
}

namespace ksys::res {

class ModelResource;

/// Binds a set of textures to the model that owns this object.
class ModelTextureBinding {
public:
    /// Describes the textures that should be bound to a model.
    struct CreateArg {
        CreateArg();

        sead::Heap* mHeap = nullptr;                   // 0x00
        ModelResource* mModelResource = nullptr;       // 0x08
        sead::PtrArrayImpl* mTextures = nullptr;       // 0x10
        gsys::Model* mModel = nullptr;                 // 0x18
        void* mExtraTexture = nullptr;                 // 0x20
        sead::PtrArrayImpl* mExtraTextures = nullptr;  // 0x28
        sead::SafeStringBase<char> mName;              // 0x30
    };

    ModelTextureBinding();
    virtual ~ModelTextureBinding();

    /// Binds the textures described by the given argument to the model.
    bool bind(const CreateArg& arg);

    /// Releases the heaps and arrays owned by this binding.
    void finalize();

private:
    sead::Heap* mHeap = nullptr;       // 0x08
    void* _10 = nullptr;               // 0x10
    void* _18 = nullptr;               // 0x18
    void* _20 = nullptr;               // 0x20
    sead::SafeStringBase<char> mName;  // 0x28
};
KSYS_CHECK_SIZE_NX150(ModelTextureBinding, 0x38);

}  // namespace ksys::res
