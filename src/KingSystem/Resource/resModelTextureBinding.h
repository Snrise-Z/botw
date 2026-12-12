#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {

/// Binds a set of textures to the model that owns this object.
class ModelTextureBinding {
public:
    ModelTextureBinding();
    virtual ~ModelTextureBinding();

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
