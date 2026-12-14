#pragma once

#include <basis/seadTypes.h>
#include "common/aglTextureEnum.h"

// Declaration for an agl type that is used by the game but is missing from the pinned agl
// submodule. Keep it here until agl gains it upstream.

namespace agl {

/// Computes the size of texture data, taking the tiled layout into account.
class TextureTileConverter {
public:
    enum class Mode {
        cMode_Default = 0,
        cMode_1 = 1,
        cMode_2 = 2,
    };

    static u32 calcByteSize(TextureType type, TextureFormat format, int width, int height,
                            int depth, int mip_levels, Mode mode);
};

}  // namespace agl
