#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class TexMap;
}

namespace eui {

/// Layout of the nn::ui2d::Material members that the multi filter reaches into. The NintendoWare
/// header does not expose the material's texture maps, so they are described here.
class MultiFilterMaterial {
public:
    u8 _0[0x14];                // 0x00
    u32 mTexMapCounts;          // 0x14, the low two bits hold the number of texture maps
    nn::ui2d::TexMap* mTexMap;  // 0x18
};
KSYS_CHECK_SIZE_NX150(MultiFilterMaterial, 0x20);

}  // namespace eui
