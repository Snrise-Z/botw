#include <gsys/gsysCSUtil.h>

#include <common/aglDrawContext.h>
#include <mc/seadCoreInfo.h>
#include <nn/vfx/System.h>
#include <nn/vfx/detail/vfx_Shader.h>

namespace gsys {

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

}  // namespace gsys
