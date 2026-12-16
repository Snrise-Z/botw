#include "gsys/gsysParticleCS.h"

#include <common/aglDrawContext.h>
#include <gfx/seadGraphicsContext.h>
#include <gfx/seadViewport.h>
#include <math/seadMathCalcCommon.h>
#include <utility/aglDynamicTextureAllocator.h>

#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleMgr.h"

namespace gsys {

// NON_MATCHING: the two independent address computations that the inlined render target texture
// application passes to the texture assignment (the render target's texture and the source
// texture) are scheduled in the opposite order; everything else is identical.
void ParticleCS::prepareWater(agl::DrawContext* context, ParticleMgr* mgr, ParticleDrawArg* arg,
                              const s32* list, s32 count) {
    if (!mgr->mFlags.isOn(ParticleMgr::Flag::WaterCS))
        return;

    // The water buffer is half the size of the depth buffer of the view the particles are drawn
    // for, and it is never smaller than a single pixel.
    const agl::RenderTargetDepth* depth_buffer =
        arg->mRenderContext->mFrameBuffer->getRenderTargetDepth();
    const s32 width = sead::Mathi::max(static_cast<s32>(depth_buffer->getWidth()), 1) / 2;
    const s32 height = sead::Mathi::max(depth_buffer->getMinHeight_(),
                                        static_cast<s32>(depth_buffer->getHeight())) /
                       2;

    agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
        context, sead::SafeString("eff_offscr"),
        agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB, width, height, 1, nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);

    arg->mWaterTexture = texture;
    arg->mWaterColor.applyTextureData(*texture);

    arg->mWaterBuffer.setRenderTargetDepth(nullptr);
    arg->mWaterBuffer.setVirtualSize(sead::Vector2f(width, height));
    arg->mWaterBuffer.setPhysicalArea(sead::BoundBox2f(0.0f, 0.0f, width, height));
    arg->mWaterBuffer.bind(context);

    sead::Viewport viewport(arg->mWaterBuffer);
    viewport.apply(context, arg->mWaterBuffer);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.apply(context);

    arg->mWaterColor.invalidateGPUCache(context);

    const sead::Color4f clear_color(0.0f, 0.0f, 0.0f, 0.0f);
    arg->mWaterBuffer.clear(context, sead::FrameBuffer::cColor, clear_color, 1.0f, 0);

    // The particles that the water buffer is filled with belong to the particle pass with index
    // 3, which has no enumerator in ParticlePass yet.
    arg->mPass = static_cast<ParticlePass>(3);
    arg->mShaderType = ParticleShaderType::Normal;
    arg->mAlphaTestPass = PtclAOnlyPassType::Opa;
    mgr->drawList(context, list, count, 1u << static_cast<s32>(arg->mPass), arg, true);

    arg->mPass = ParticlePass::Water;
    arg->mShaderType = ParticleShaderType::Normal;
    arg->mAlphaTestPass = PtclAOnlyPassType::Opa;

    arg->mWaterColor.invalidateGPUCache(context);
    arg->mWaterPostSampler.applyTextureData(*arg->mWaterTexture);
    arg->mRenderContext->bindDefaultFrameBuffer(context, false);
}

void ParticleCS::disorganizeWater(ParticleMgr* mgr, ParticleDrawArg* arg) {
    if (!mgr->mFlags.isOn(ParticleMgr::Flag::WaterCS))
        return;

    agl::utl::DynamicTextureAllocator::instance()->free(arg->mWaterTexture);
}

void ParticleCS::disorganizeMetaball(ParticleMgr* mgr, ParticleDrawArg* arg) {
    if (!mgr->mFlags.isOn(ParticleMgr::Flag::MetaballCS))
        return;

    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();
    if (arg->mMetaballTextureA != nullptr) {
        allocator->free(arg->mMetaballTextureA);
        arg->mMetaballTextureA = nullptr;
    }

    if (arg->mMetaballTextureB != nullptr) {
        allocator->free(arg->mMetaballTextureB);
        arg->mMetaballTextureB = nullptr;
    }
}

}  // namespace gsys
