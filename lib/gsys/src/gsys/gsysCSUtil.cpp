#include <gsys/gsysCSUtil.h>

#include <common/aglDrawContext.h>
#include <mc/seadCoreInfo.h>
#include <nn/gfx/gfx_CommandBuffer.h>
#include <nn/gfx/gfx_DescriptorSlot.h>
#include <nn/vfx/System.h>
#include <nn/vfx/detail/vfx_Shader.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "gsys/gsysParticleSystemCoreState.h"

namespace gsys {

namespace {

/// Returns the per-core render state of the particle system for the given core.
const ParticleSystemCoreState* getCoreState(const nn::vfx::System* system, s32 core) {
    return reinterpret_cast<const ParticleSystemCoreState*>(system->mCoreStates) + core;
}

}  // namespace

bool CSUtil::GetUboTempBuffer(nn::vfx::System* system, CustomShaderUbo* ubo, u32 size) {
    const s32 core = sead::CoreInfo::getCurrentCoreId();
    ubo->mHostAddress = system->AllocFromTempBuffer(core, &ubo->mGpuAddress, size);
    return ubo->mHostAddress != nullptr;
}

void CSUtil::BindCustomShaderUbo(agl::DrawContext* draw_context, nn::vfx::detail::Shader* shader,
                                 CustomShaderUbo* ubo,
                                 nn::vfx::CustomShaderConstantBufferIndex index, u32 size) {
    shader->BindCustomShaderUniformBlock(draw_context->getCommandBuffer(), index, &ubo->mGpuAddress,
                                         size);
}

// NON_MATCHING: the library declares CustomShaderConstantBufferIndex with a signed underlying
// type, so the compiler widens the index to a pointer-sized offset as a signed value where the
// original widens it as an unsigned value (the enum is unsigned in the original). The wrapper and
// every instruction are otherwise identical.
void CSUtil::SetCommonCustomShaderConstantBuffer(nn::vfx::System* system,
                                                 nn::vfx::CustomShaderConstantBufferIndex index,
                                                 void* host_address, unsigned long size) {
    system->SetCommonCustomShaderConstantBuffer(index, host_address, size);
}

// NON_MATCHING: the compiler schedules the two descriptor slot stores and the two slot loads
// separately where the original pairs them. The setup, the slot conditions and the two
// SetTextureAndSampler calls are identical.
void CSUtil::BindCustomShaderTexture(agl::DrawContext* draw_context, nn::vfx::System* system,
                                     nn::vfx::CustomShaderTextureType type,
                                     const agl::TextureSampler* sampler) {
    if (sampler == nullptr)
        return;

    // The texture fields are protected in agl, so view the texture through an accessor.
    const auto* texture = static_cast<const agl::TextureDataAccessor*>(&sampler->getTextureData());
    texture->mTexture.setReference_();

    nn::gfx::DescriptorSlotData texture_slot_data;
    texture_slot_data.value = texture->mImageByteSize;

    nn::gfx::DescriptorSlotData sampler_slot_data;
    sampler->update();
    sampler_slot_data.value = static_cast<u32>(sampler->getSamplerId());

    const ParticleSystemCoreState* state = getCoreState(system, sead::CoreInfo::getCurrentCoreId());
    if (state->mCustomShaderTextureSlots == nullptr)
        return;

    const CustomShaderTextureSlot& slot =
        state->mCustomShaderTextureSlots->mSlots[static_cast<u32>(type)];

    const nn::gfx::DescriptorSlot& texture_slot =
        nn::gfx::DescriptorSlot::DataToAccessor(texture_slot_data);
    const nn::gfx::DescriptorSlot& sampler_slot =
        nn::gfx::DescriptorSlot::DataToAccessor(sampler_slot_data);

    // The SDK's TCommandBuffer forwards SetTextureAndSampler to this implementation inline; the
    // vendor header only declares the forwarder, so call the implementation directly.
    nn::gfx::detail::CommandBufferImpl<nn::gfx::ApiVariationNvn8>* command_buffer =
        draw_context->getCommandBuffer();
    if (slot.mVertexSlot != -1)
        command_buffer->SetTextureAndSampler(slot.mVertexSlot, nn::gfx::ShaderStage_Vertex,
                                             texture_slot, sampler_slot);
    if (slot.mPixelSlot != -1)
        command_buffer->SetTextureAndSampler(slot.mPixelSlot, nn::gfx::ShaderStage_Pixel,
                                             texture_slot, sampler_slot);
}

}  // namespace gsys
