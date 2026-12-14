#include <gsys/gsysGraphics.h>

#include <common/aglDrawContext.h>
#include <nvn/nvn_FuncPtrInline.h>

namespace gsys {

// NON_MATCHING: sead::Graphics::BlendFactor has an 8-bit underlying type, so converting it to the
// 32-bit NVN blend enums inserts zero-extension masks that the original does not need.
void setBlendFactorMRT(agl::DrawContext* draw_context, u32 target,
                       sead::Graphics::BlendFactor src_color, sead::Graphics::BlendFactor dst_color,
                       sead::Graphics::BlendEquation color_equation,
                       sead::Graphics::BlendFactor src_alpha, sead::Graphics::BlendFactor dst_alpha,
                       sead::Graphics::BlendEquation alpha_equation) {
    NVNcommandBuffer* command_buffer =
        draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;

    NVNblendState blend_state;
    nvnBlendStateSetDefaults(&blend_state);

    NVNcolorState color_state;
    nvnColorStateSetDefaults(&color_state);

    nvnColorStateSetBlendEnable(&color_state, target, NVNboolean(1));
    nvnBlendStateSetBlendTarget(&blend_state, target);
    nvnBlendStateSetBlendFunc(
        &blend_state, static_cast<NVNblendFunc>(src_color), static_cast<NVNblendFunc>(dst_color),
        static_cast<NVNblendFunc>(src_alpha), static_cast<NVNblendFunc>(dst_alpha));
    nvnBlendStateSetBlendEquation(&blend_state, static_cast<NVNblendEquation>(color_equation),
                                  static_cast<NVNblendEquation>(alpha_equation));

    nvnCommandBufferBindBlendState(command_buffer, &blend_state);

    nvnColorStateSetLogicOp(&color_state, NVN_LOGIC_OP_COPY);
    nvnCommandBufferBindColorState(command_buffer, &color_state);
}

}  // namespace gsys
