#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Material;
}

namespace eui {

/// Layout of the nn::ui2d::Material members that MassDrawPane reads. The NintendoWare header does
/// not expose the material's colour or texture maps, so they are described here.
class MassDrawMaterial {
public:
    u8 _0[0xc];                 // 0x00
    u8 mColor[4];               // 0x0c
    u32 mTextureCounts;         // 0x10
    u32 mTexMapCounts;          // 0x14
    nn::ui2d::TexMap* mTexMap;  // 0x18
};
KSYS_CHECK_SIZE_NX150(MassDrawMaterial, 0x20);

}  // namespace eui
