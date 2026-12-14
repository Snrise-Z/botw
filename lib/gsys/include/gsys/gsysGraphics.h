#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadGraphics.h>

namespace agl {
class DrawContext;
}

namespace gsys {

/// Configures an MRT blend target directly on the NVN command buffer of the given draw context.
///
/// sead's GraphicsNvn blend back-end is a stub, so the renderer sets up the NVN blend and color
/// states itself.
void setBlendFactorMRT(agl::DrawContext* draw_context, u32 target,
                       sead::Graphics::BlendFactor src_color, sead::Graphics::BlendFactor dst_color,
                       sead::Graphics::BlendEquation color_equation,
                       sead::Graphics::BlendFactor src_alpha, sead::Graphics::BlendFactor dst_alpha,
                       sead::Graphics::BlendEquation alpha_equation);

}  // namespace gsys
