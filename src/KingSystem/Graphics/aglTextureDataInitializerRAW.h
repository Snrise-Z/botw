#pragma once

#include <basis/seadTypes.h>
#include "common/aglGPUCommon.hpp"
#include "common/aglTextureData.h"
#include "common/aglTextureEnum.h"

namespace sead {
class Heap;
}

namespace agl {

/// Initializes an agl::TextureData from a raw image. Only the variant used by the decompiled
/// callers is declared here; the real class lives in Nintendo's agl library.
class TextureDataInitializerRAW {
public:
    static void initialize(TextureData* texture_data, GPUMemVoidAddr addr, u64 size,
                           TextureFormat format, int width, int height, sead::Heap* heap);
};

}  // namespace agl
