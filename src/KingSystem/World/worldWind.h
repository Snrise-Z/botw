#pragma once

#include <nn/gfx/gfx_ResTextureData.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::world {

/// The wind resource object allocated by WindMgr::init_ that owns the wind texture.
class Wind {
public:
    virtual ~Wind() = default;

    u8 _8[0x1b8 - 0x08];                      // 0x08
    nn::gfx::ResTextureData mResTextureData;  // 0x1b8
    u8 _258[0x10];                            // 0x258
};
KSYS_CHECK_SIZE_NX150(Wind, 0x268);

}  // namespace ksys::world
