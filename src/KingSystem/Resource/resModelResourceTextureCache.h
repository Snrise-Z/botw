#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

class ModelResource;

/// Caches the texture resources that are referenced by a model's texture bindings.
class ModelResourceTextureCache {
public:
    /// One cached texture entry. The entry is a single word that doubles as the free list link
    /// while the entry is unused. The backing allocation is split in two halves: the entries and,
    /// right after them, the pointer buffer of mArray.
    struct Entry {
        union {
            u32 mKey;
            Entry* mNext;
        };
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x8);

    ModelResourceTextureCache();
    virtual ~ModelResourceTextureCache();

    void clear();

private:
    ModelResource* mModel = nullptr;  // 0x08
    sead::PtrArray<Entry> mArray;     // 0x10
    Entry* mFreeList = nullptr;       // 0x20
    Entry* mBuffer = nullptr;         // 0x28
};
KSYS_CHECK_SIZE_NX150(ModelResourceTextureCache, 0x30);

}  // namespace ksys::res
