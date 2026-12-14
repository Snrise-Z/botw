#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/System/UI/euiMultiFilterTexMatrix.h"
#include "KingSystem/System/UI/euiMultiFilterTexPattern.h"
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// Layout of the nn::ui2d::Material members that the multi filter reaches into. The NintendoWare
/// header does not expose the material's texture maps, so they are described here.
class MultiFilterMaterial {
public:
    u8 _0[0x10];  // 0x00
    /// Packed counts of the material's texture arrays: bits 0-1 hold the number of texture maps,
    /// bits 2-3 the number of texture coordinate matrices.
    u32 mTextureCounts;         // 0x10
    u32 mTexMapCounts;          // 0x14, the low two bits hold the number of texture maps
    nn::ui2d::TexMap* mTexMap;  // 0x18

    /// The texture coordinate matrices, stored after the texture map array.
    MultiFilterTexMatrix* getTexMatrix() const {
        return reinterpret_cast<MultiFilterTexMatrix*>(
            reinterpret_cast<u8*>(mTexMap) + (mTextureCounts & 3) * sizeof(nn::ui2d::TexMap));
    }

    /// The texture coordinate patterns, stored after the texture coordinate matrices.
    MultiFilterTexPattern* getTexPattern() const {
        return reinterpret_cast<MultiFilterTexPattern*>(
            reinterpret_cast<u8*>(mTexMap) + (mTextureCounts & 3) * sizeof(nn::ui2d::TexMap) +
            ((mTextureCounts >> 2) & 3) * sizeof(MultiFilterTexMatrix));
    }
};
KSYS_CHECK_SIZE_NX150(MultiFilterMaterial, 0x20);

}  // namespace eui
