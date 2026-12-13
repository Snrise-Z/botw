#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) nn::ui2d texture map type used by the UI code.

namespace nn::ui2d {

class TextureInfo;

/// A texture map describing how a material samples a texture.
class TexMap {
public:
    TexMap();
    TexMap(const TextureInfo* info);
    void Set(const TextureInfo* info);

    u64 _0 = 0;                       // 0x00
    TextureInfo* mTexture = nullptr;  // 0x08
};
KSYS_CHECK_SIZE_NX150(TexMap, 0x10);

}  // namespace nn::ui2d
