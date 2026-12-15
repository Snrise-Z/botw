#pragma once

#include <basis/seadTypes.h>

namespace ksys::gfx {

/// An owned array of lights.
///
/// The manager allocates the array with `new T[]`; the element count is therefore only stored
/// in the array cookie and the array is released by LightList::destroy().
template <typename T>
struct LightPool {
    s32 mCount = 0;       // 0x00
    T* mItems = nullptr;  // 0x08
};

}  // namespace ksys::gfx
