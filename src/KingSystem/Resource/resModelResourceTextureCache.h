#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// Caches the texture resources that are referenced by a model's texture bindings.
class ModelResourceTextureCache {
public:
    ModelResourceTextureCache();
    virtual ~ModelResourceTextureCache();

    void x();

private:
    sead::Heap* mHeap = nullptr;  // 0x08
    s32 mNum = 0;                 // 0x10
    void** mArray = nullptr;      // 0x18
    void* _20 = nullptr;          // 0x20
    void* _28 = nullptr;          // 0x28
};
KSYS_CHECK_SIZE_NX150(ModelResourceTextureCache, 0x30);

}  // namespace ksys::res
