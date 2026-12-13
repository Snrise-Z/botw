#pragma once

#include <gfx/seadGraphics.h>
#include <nn/gfx/gfx_Device.h>

namespace sead {

/// sead::GraphicsNvn keeps the graphics device at 0x48, past the modelled part of sead::Graphics,
/// so it is made accessible here without changing the library.
class GraphicsAccessor : public Graphics {
public:
    nn::gfx::Device* getDevice() const { return mDevice; }

private:
    u8 _30[0x48 - 0x30];       // 0x30
    nn::gfx::Device* mDevice;  // 0x48
};

}  // namespace sead
