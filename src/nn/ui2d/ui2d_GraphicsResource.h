#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/gfx/gfx_Types.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the nn::ui2d graphics resource used by the eui UI code. The nnware headers in
// this repository do not declare it, so it is modelled here (only the members and methods the
// decompiled code uses).

namespace nn::ui2d {

class GraphicsResource {
public:
    GraphicsResource();
    ~GraphicsResource();

    void Setup(gfx::Device* device, s32 arg, gfx::MemoryPool* pool = nullptr, s64 arg3 = 0,
               u64 arg4 = 0);
    void Finalize(gfx::Device* device);

    void RegisterCommonSamplerSlot(bool (*func)(gfx::DescriptorSlot*, const gfx::Sampler&, void*),
                                   void* arg);
    void UnregisterCommonSamplerSlot(void (*func)(gfx::DescriptorSlot*, const gfx::Sampler&, void*),
                                     void* arg);

private:
    u8 _0[0xab8];
};
KSYS_CHECK_SIZE_NX150(GraphicsResource, 0xab8);

}  // namespace nn::ui2d
