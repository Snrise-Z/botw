#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) nn::ui2d texture info type used by the UI code.

namespace nn::ui2d {

class ResourceTextureInfo;

/// Describes the texture that a UI material uses.
class TextureInfo {
public:
    virtual ~TextureInfo() = default;

    // -1 is the "no texture" sentinel used by the original constructor.
    ResourceTextureInfo* mTexture = reinterpret_cast<ResourceTextureInfo*>(-1);  // 0x08
    u32 _10 = 0;                                                                 // 0x10
};
KSYS_CHECK_SIZE_NX150(TextureInfo, 0x18);

}  // namespace nn::ui2d
