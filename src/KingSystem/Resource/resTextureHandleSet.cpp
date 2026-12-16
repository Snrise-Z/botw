#include "KingSystem/Resource/resTextureHandleSet.h"

#include "KingSystem/Resource/resTextureHandle.h"

namespace ksys::res {

TextureHandleSet::TextureHandleSet() = default;

// NON_MATCHING: the vtable pointer store, the handle-list loads and the element loop
// are scheduled/lowered differently (an index loop instead of a countdown).
TextureHandleSet::~TextureHandleSet() {
    for (u32 i = 0; i < mNumHandles; ++i) {
        void* reserved;
        mHandles[i].invalidate_(&reserved);
    }

    if (mHandles) {
        delete[] mHandles;
        mHandles = nullptr;
        mNumHandles = 0;
    }

    mFlags &= ~0x4;
}

TextureHandleSet::LoadArg::LoadArg() = default;

// The explicit member destructor call keeps this destructor non-trivial so the compiler
// emits the vtable store, matching the original; the member destructor itself is trivial.
TextureHandleSet::LoadArg::~LoadArg() {
    mPath.~SafeStringBase();
}

}  // namespace ksys::res
