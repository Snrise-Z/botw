#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// The texture slots a custom shader samples a custom shader texture through, for one custom
/// shader texture type and one shader stage.
struct CustomShaderTextureSlot {
    /// The slot the pixel shader samples the texture through, or -1 when the stage does not sample
    /// it.
    s32 mPixelSlot;  // 0x00
    /// The slot the vertex shader samples the texture through, or -1 when the stage does not
    /// sample it.
    s32 mVertexSlot;  // 0x04
};

}  // namespace gsys
