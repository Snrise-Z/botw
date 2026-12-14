/**
 * @file DrawInfo.h
 * @brief Per-screen draw information.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>
#include "KingSystem/Utils/Types.h"

namespace nn::font {
class GpuBuffer;
}

namespace nn::ui2d {

/// Base draw information that a layout is calculated and drawn with.
class DrawInfo {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    DrawInfo();
    virtual ~DrawInfo();

    u8 _8[0xc8 - 0x08];  // 0x08

    /// GPU buffers holding the vertex and pixel shader constants of the drawn screens; set up by
    /// the screen's constant buffer.
    nn::font::GpuBuffer* mVertexShaderGpuBuffer;  // 0xc8
    nn::font::GpuBuffer* mPixelShaderGpuBuffer;   // 0xd0

    u8 _d8[0xf8 - 0xd8];  // 0xd8
};
KSYS_CHECK_SIZE_NX150(DrawInfo, 0xf8);

}  // namespace nn::ui2d
