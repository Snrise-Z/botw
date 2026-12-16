#pragma once

#include <container/seadPtrArray.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Graphics/gfxLightPool.h"

namespace ksys::gfx {

/// A pool of lights of one type together with the two lists the manager uses to keep track of
/// the lights that are currently registered.
template <typename T>
struct LightList {
    /// Releases the pool and the registration lists.
    ///
    /// This is called explicitly from the manager's destructor (and not from a LightList
    /// destructor) so that the original's destruction order is preserved.
    void destroy() {
        mRegistered.freeBuffer();
        mAvailable.freeBuffer();
        if (mPool.mItems) {
            delete[] mPool.mItems;
            mPool.mItems = nullptr;
            mPool.mCount = 0;
        }
    }

    sead::CriticalSection mCS;       // 0x00
    LightPool<T> mPool;              // 0x40
    sead::PtrArrayImpl mAvailable;   // 0x50
    sead::PtrArrayImpl mRegistered;  // 0x60
};

}  // namespace ksys::gfx
