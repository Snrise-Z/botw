#pragma once

#include <basis/seadTypes.h>
#include <nn/font/nnFontGpuBuffer.h>
#include <nn/gfx/gfx_Common.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class DrawInfo;
}

namespace eui {

/// GPU buffer that holds the shader parameters shared by the UI screens.
class ConstantBuffer : public nn::gfx::detail::MemoryPoolImpl<nn::gfx::ApiVariationNvn8> {
public:
    /// Configuration used to allocate the buffer.
    struct InitConfig {
        InitConfig();

        u64 mBuffer0Size;  // 0x00
        u64 mBuffer1Size;  // 0x08
        u8 mFlag;          // 0x10
    };
    KSYS_CHECK_SIZE_NX150(InitConfig, 0x18);

    ConstantBuffer();

    void initialize(sead::Heap* heap, const InitConfig& config);
    void map();
    void unmap();
    void setToDrawInfo(nn::ui2d::DrawInfo* draw_info);

private:
    nn::font::GpuBuffer mGpuBuffer0;  // 0x120
    nn::font::GpuBuffer mGpuBuffer1;  // 0x160
    void* mMemory;                    // 0x1a0

public:
    /// Index of the buffer half that is currently active; toggled after every update.
    s8 mBufferIndex;  // 0x1a8

private:
    bool mGpuBuffer0Valid;   // 0x1a9
    bool mGpuBuffer1Valid;   // 0x1aa
    u8 _1ab[0x1b0 - 0x1ab];  // 0x1ab
};
KSYS_CHECK_SIZE_NX150(ConstantBuffer, 0x1b0);

}  // namespace eui
