#pragma once

#include <basis/seadTypes.h>

#include "gsys/gsysCustomShaderTextureSlot.h"

namespace gsys {

/// The custom shader texture slots of a shader of the VFX library. The library fills the slots of
/// every custom shader texture type when it builds the shader; the game reads them when it binds a
/// custom shader texture.
struct CustomShaderTextureSlotTable {
    u8 _00[0x14];  // 0x00
    /// The slots of every custom shader texture type, indexed by that type.
    CustomShaderTextureSlot mSlots[1];  // 0x14
};

}  // namespace gsys
