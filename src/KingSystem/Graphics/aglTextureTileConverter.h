#pragma once

#include <basis/seadTypes.h>
#include "common/aglTextureEnum.h"

namespace agl {

/// Computes the size of texture tiles. Only the parts needed by the decompiled callers are
/// declared here; the real class lives in Nintendo's agl library.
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
