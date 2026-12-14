#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) nn::ui2d texture info type used by the UI code.

namespace nn::ui2d {

class ResourceTextureInfo;

/// Describes the texture that a UI material uses.
class TextureInfo {
public:
    // The destructor is trivial in the original (no call is emitted when a TextureInfo member is
    // destroyed), but the class still has a vtable pointer that the constructor stores.
    virtual ~TextureInfo() = default;

    // -1 is the "no texture" sentinel the original constructor stores.
    ResourceTextureInfo* mTexture = reinterpret_cast<ResourceTextureInfo*>(-1);  // 0x08

    /// The size of the texture.
    u16 mWidth = 0;   // 0x10
    u16 mHeight = 0;  // 0x12
    u8 _14[4];        // 0x14
};
KSYS_CHECK_SIZE_NX150(TextureInfo, 0x18);

}  // namespace nn::ui2d
