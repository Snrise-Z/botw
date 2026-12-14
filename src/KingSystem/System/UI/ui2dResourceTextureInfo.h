#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) nn::ui2d resource texture info type used by the UI
// code. It holds the GPU texture that a ui2d resource describes.

namespace nn::ui2d {

class ResourceTextureInfo {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    ResourceTextureInfo() : mTextureHandle(reinterpret_cast<void*>(-1)) {}
    virtual ~ResourceTextureInfo() = default;

    void* mTextureHandle;  // 0x08
    const void* mData;     // 0x10
};
KSYS_CHECK_SIZE_NX150(ResourceTextureInfo, 0x18);

}  // namespace nn::ui2d
