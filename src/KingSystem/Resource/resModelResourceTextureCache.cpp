#include "KingSystem/Resource/resModelResourceTextureCache.h"
#include "KingSystem/Resource/resModelResource.h"

namespace ksys::res {

ModelResourceTextureCache::ModelResourceTextureCache() = default;

// NON_MATCHING: identical control flow and results; the emitted code differs only in register
// allocation (one extra callee-saved register) and in how the final reset stores are merged.
ModelResourceTextureCache::~ModelResourceTextureCache() {
    clear();
}

// NON_MATCHING: identical control flow and results; the emitted code differs only in register
// allocation (one extra callee-saved register) and in how the final reset stores are merged.
void ModelResourceTextureCache::clear() {
    if (!mArray.data())
        return;

    for (Entry& entry : mArray)
        mModel->removeTextureHandle(entry.mKey);

    if (mArray.data()) {
        s32 i = 0;
        while (i < mArray.size()) {
            Entry* entry = mArray(i);
            entry->mNext = mFreeList;
            mFreeList = entry;
            ++i;
        }
    }

    mArray.clear();
    if (mBuffer) {
        delete[] mBuffer;
        mBuffer = nullptr;
    }
    mArray = {};
    mFreeList = nullptr;
}

}  // namespace ksys::res
