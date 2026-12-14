#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) nn::ui2d resource texture info type used by the UI
// code. It holds the GPU texture that a ui2d resource describes. Only the vtable pointer and the
// two members the decompiled code touches are modelled; the nn::ui2d RTTI is not needed here.

namespace nn::ui2d {

class ResourceTextureInfo {
public:
    ResourceTextureInfo() : mTextureHandle(reinterpret_cast<void*>(-1)) {}
    virtual ~ResourceTextureInfo() = default;

    void* mTextureHandle;  // 0x08
    const void* mData;     // 0x10
};
KSYS_CHECK_SIZE_NX150(ResourceTextureInfo, 0x18);

}  // namespace nn::ui2d
