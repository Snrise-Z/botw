#include <gsys/gsysRenderBufferContext.h>

#include <gfx/seadGraphicsContext.h>
#include <math/seadMathCalcCommon.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglImageFilter2D.h>
#include <utility/aglPrimitiveShape.h>
#include <utility/aglVertexAttributeHolder.h>

#include <common/aglDrawContext.h>
#include <common/aglShaderProgram.h>
#include <gsys/gsysShaderHolder.h>

#include "KingSystem/Graphics/aglIndexStream.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "gsys/gsysGraphicsContextFields.h"

namespace gsys {

RenderBufferContext::BufferData::BufferData() {
    mRenderBuffer.setRenderTargetColor(0, &mColor0);
    mRenderBuffer.setRenderTargetDepth(&mDepth);

    mSampler0.mSamplerObject.mMagFilter = 1;
    mSampler0.mSamplerObject.mMinFilter = 1;
    mSampler0.mSamplerObject.mMipFilter = 0;
    mSampler0.setDirtyFlag(4);

    mSampler1.mSamplerObject.mMagFilter = 0;
    mSampler1.mSamplerObject.mMinFilter = 0;
    mSampler1.mSamplerObject.mMipFilter = 0;
    mSampler1.setDirtyFlag(4);

    mSampler3.mSamplerObject.mMagFilter = 0;
    mSampler3.mSamplerObject.mMinFilter = 0;
    mSampler3.mSamplerObject.mMipFilter = 0;
    mSampler3.setDirtyFlag(4);
}

// NON_MATCHING: the texture release code is identical; only the register allocation and
// instruction scheduling of the inlined TextureSampler destructors differ.
RenderBufferContext::BufferData::~BufferData() {
    if (mTexture0 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(mTexture0);
        mTexture0 = nullptr;
    }
    if (mTexture1 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(mTexture1);
        mTexture1 = nullptr;
        mHiZAddr.invalidate();
    }
    if (mTexture2 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(mTexture2);
        mTexture2 = nullptr;
    }
}

void RenderBufferContext::applyColorTargetTextureData(s32 view_index,
                                                      const agl::TextureData& texture,
                                                      bool half_resolution) {
    getContext(view_index)
        .mBufferData[half_resolution]
        .mRenderBuffer.getRenderTargetColor(0)
        ->applyTextureData(texture);
}

// NON_MATCHING: the same calls are made with the same arguments in the same order; the code
// differs only in register allocation and instruction scheduling (the original rematerializes the
// buffer context pointer and sets up the copy pass arguments in both branches of the gamma test).
void RenderBufferContext::allocRenderBuffer(agl::DrawContext* draw_context, s32 view_index,
                                            u32 flags, const sead::Color4f& clear_color) {
    Context& ctx = getContext(view_index);
    BufferData& buf = ctx.mBufferData[0];

    const sead::BoundBox2f& physical_area = buf.mRenderBuffer.getPhysicalArea();
    const u32 width = static_cast<u32>(physical_area.getSizeX());
    const u32 height = static_cast<u32>(physical_area.getSizeY());

    // GPUMemVoidAddr is laid out like the GPUMemAddrBase that owns the hierarchical Z buffer.
    agl::TextureData* depth_texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
        draw_context, sead::SafeString("gsys::RenderBuffer::depth"), mDepthFormat, width, height, 1,
        (mFlags & Option_EnableHiZ) != 0 ? reinterpret_cast<agl::GPUMemVoidAddr*>(&buf.mHiZAddr) :
                                           nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
    buf.mTexture1 = depth_texture;
    buf.mDepth.applyTextureData(*depth_texture);
    buf.mDepth.setHiZBuffer((mFlags & Option_EnableHiZ) != 0 ? buf.mHiZAddr :
                                                               agl::GPUMemAddrBase());

    const agl::detail::Surface& depth_surface =
        static_cast<const agl::TextureDataAccessor*>(
            static_cast<const agl::TextureData*>(&buf.mDepth))
            ->mSurface;
    const agl::detail::Surface& color_surface =
        static_cast<const agl::TextureDataAccessor*>(
            static_cast<const agl::TextureData*>(&ctx.mColor0))
            ->mSurface;

    // The render buffer is only drawn into the depth target when it covers the same area as the
    // colour target of the screen buffer.
    if (sead::Mathu::max(static_cast<u32>(depth_surface.mWidth), 1u) ==
            sead::Mathu::max(static_cast<u32>(color_surface.mWidth), 1u) &&
        sead::Mathi::max(buf.mDepth.getMinHeight_(), static_cast<s32>(depth_surface.mHeight)) ==
            sead::Mathi::max(ctx.mColor0.getMinHeight_(),
                             static_cast<s32>(color_surface.mHeight))) {
        ctx.mRenderBuffer0.setRenderTargetDepth(&buf.mDepth);
    }

    agl::TextureData* color_texture = nullptr;
    if ((ctx.mFlags & Context::Flag_ColorTarget) != 0) {
        const agl::TextureFormat format = (ctx.mFlags & Context::Flag_ColorTargetRGBA8) != 0 ?
                                              agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm :
                                              mColorFormat;
        if ((flags & 0x8) != 0) {
            ctx.mTexture1.initialize_(agl::TextureType::cTextureType_2D, format, width, height, 1,
                                      1, static_cast<agl::TextureAttribute>(2),
                                      static_cast<agl::MultiSampleType>(0), true);
            const agl::detail::Surface& context_texture_surface =
                static_cast<const agl::TextureDataAccessor*>(&ctx.mTexture1)->mSurface;
            if (context_texture_surface.mStorageSize <= color_surface.mStorageSize) {
                ctx.mTexture1.shareImagePtr(ctx.mColor0);
                color_texture = &ctx.mTexture1;
            }
        }
        if (color_texture == nullptr) {
            color_texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
                draw_context, sead::SafeString("gsys::RenderBuffer::color"), format, width, height,
                1, nullptr, static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true,
                false);
            buf.mTexture0 = color_texture;
        }
        buf.mColor0.applyTextureData(*color_texture);
    }

    buf.mSampler0.applyTextureData(buf.mColor0);
    buf.mSampler1.applyTextureData(buf.mDepth);
    buf.mRenderBuffer.bind(draw_context);
    buf.mViewport.apply(draw_context, buf.mRenderBuffer);

    if ((flags & 0x1) == 0) {
        ctx.mFlags = (ctx.mFlags & ~(Context::Flag_Allocated | Context::Flag_Cleared)) |
                     Context::Flag_Allocated;
        return;
    }
    ctx.mFlags |= Context::Flag_Allocated | Context::Flag_Cleared;

    // The colour target is only cleared when the colour copy of the previous buffer is not drawn.
    u32 clear_flag = sead::FrameBuffer::cDepth;
    if (((flags & 0x2) == 0 || color_texture == nullptr) && (flags & 0x4) != 0)
        clear_flag |= sead::FrameBuffer::cColor;

    if ((mDebugFlags & DebugFlag_SlowClear) != 0) {
        buf.mRenderBuffer.clear(draw_context, 0, clear_flag, clear_color, 1.0f, 0);
    } else {
        const sead::Viewport viewport(buf.mRenderBuffer);
        buf.mRenderBuffer.fastClear(draw_context, 0, clear_flag, clear_color, 1.0f, 0, viewport,
                                    true);
    }

    if (color_texture == nullptr || (flags & 0x2) == 0)
        return;

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setBlendEnableMask(0);
    graphics_context.apply(draw_context);

    sead::Vector2f dst_pos;
    sead::Vector2f dst_size;
    buf.mViewport.getOnFrameBufferPos(&dst_pos, buf.mRenderBuffer);
    buf.mViewport.getOnFrameBufferSize(&dst_size, buf.mRenderBuffer);
    dst_pos.y = (buf.mRenderBuffer.getPhysicalArea().getSizeY() - dst_size.y) - dst_pos.y;

    sead::Vector2f src_pos;
    sead::Vector2f src_size;
    ctx.mViewport0.getOnFrameBufferPos(&src_pos, ctx.mRenderBuffer0);
    ctx.mViewport0.getOnFrameBufferSize(&src_size, ctx.mRenderBuffer0);
    src_pos.y = (ctx.mRenderBuffer0.getPhysicalArea().getSizeY() - src_size.y) - src_pos.y;

    ctx.mSampler0.applyTextureData(ctx.mColor0);

    const sead::Viewport viewport(dst_pos.x, dst_pos.y, dst_size.x, dst_size.y);
    const sead::Vector2f scale(1.0f / ctx.mCopyScale.x, 1.0f / ctx.mCopyScale.y);
    if ((ctx.mFlags & Context::Flag_Gamma) == 0) {
        agl::utl::ImageFilter2D::drawTexture(draw_context, ctx.mSampler0, viewport, scale,
                                             sead::Vector2f(-src_pos.x, -src_pos.y));
    } else {
        agl::utl::ImageFilter2D::drawTextureGamma(draw_context, ctx.mSampler0, viewport, 2.2f,
                                                  scale, sead::Vector2f(-src_pos.x, -src_pos.y));
    }
}

// NON_MATCHING: only the point where mNLDFormat is loaded relative to the edge adjust branch
// differs; every other instruction of the routine is identical.
void RenderBufferContext::expandDepthBuffer(agl::DrawContext* draw_context, s32 view_index) {
    Context& ctx = getContext(view_index);
    if ((ctx.mFlags & Context::Flag_Cleared) == 0)
        return;

    BufferData& buf = ctx.mBufferData[0];
    if (buf.mDepth.hasHiZBuffer())
        buf.mDepth.expandHiZBuffer(draw_context);

    const bool half_nld = (ctx.mRenderFlags & Context::RenderFlag_HalfNLD) != 0;
    if (half_nld) {
        updateHalfNLD(draw_context, view_index, ctx.mRenderFlags,
                      (mFlags & Option_DepthReduce) != 0, false);
    }
    if ((ctx.mRenderFlags & Context::RenderFlag_NLD) != 0) {
        bool edge_adjust = false;
        if ((ctx.mRenderFlags & Context::RenderFlag_HalfNLD) != 0)
            edge_adjust = (ctx.mValidFlags & Context::ValidFlag_HalfColor) != 0;
        updateNLD(draw_context, view_index, mNLDFormat, edge_adjust);
    }
    if (!half_nld) {
        updateHalfNLD(draw_context, view_index, ctx.mRenderFlags,
                      (mFlags & Option_DepthReduce) != 0, false);
    }

    ctx.mFlags |= Context::Flag_NLDUpdated;
}

// NON_MATCHING: only register allocation, instruction scheduling and the shape of two branches
// differ: the original keeps the linear copy filter stores and the sampler dirty flag store in both
// branches of the filter test, while the compiler merged them into a single path here.
void RenderBufferContext::updateHalfNLD(agl::DrawContext* draw_context, s32 view_index, u32 flags,
                                        bool depth_reduce, bool quarter) {
    const u32 color_flag = quarter ? Context::ValidFlag_QuarterColor : Context::ValidFlag_HalfColor;
    const u32 depth_flag = quarter ? Context::ValidFlag_QuarterDepth : Context::ValidFlag_HalfDepth;
    if ((flags & (color_flag | depth_flag)) == 0)
        return;

    Context& ctx = getContext(view_index);
    BufferData& buf = ctx.mBufferData[quarter ? 2 : 1];

    agl::ShaderProgram* program = ShaderHolder::instance()->getArchive().getShaderProgram(3);

    sead::GraphicsContext graphics_context;
    graphics_context.setBlendEnableMask(0);

    s32 variation_index = (ctx.mFlags & Context::Flag_Perspective) != 0 ?
                              program->getVariationMacros()[2].mVariationNum :
                              0;
    if (depth_reduce)
        variation_index += program->getVariationMacros()[3].mVariationNum;

    const sead::BoundBox2f& physical_area = buf.mRenderBuffer.getPhysicalArea();
    const u32 width = static_cast<u32>(physical_area.getSizeX());
    const u32 height = static_cast<u32>(physical_area.getSizeY());

    if ((flags & color_flag) != 0) {
        agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
            draw_context,
            sead::SafeString(quarter ? "gsys::RenderBufferContext::NLD(quat)" :
                                       "gsys::RenderBufferContext::NLD(half)"),
            mNLDHalfFormat, width, height, 1, nullptr,
            static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
        buf.mTexture2 = texture;
        buf.mColor1.applyTextureData(*texture);
        buf.mSampler2.applyTextureData(*texture);
        buf.mSampler3.applyTextureData(*texture);
        buf.mRenderBuffer.setRenderTargetColor(0, &buf.mColor1);
        graphics_context.setColorMask(0xf);
        variation_index += program->getVariationMacros()[0].mVariationNum;
    } else {
        buf.mRenderBuffer.setRenderTargetColor(0, nullptr);
        graphics_context.setColorMask(0);
    }

    if ((flags & depth_flag) != 0) {
        graphics_context.setDepthTestEnable(true);
        graphics_context.setDepthWriteEnable(true);
        reinterpret_cast<GraphicsContextFields&>(graphics_context).mDepthFunc =
            static_cast<sead::Graphics::DepthFunc>(8);

        agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
            draw_context,
            sead::SafeString(quarter ? "gsys::RenderBufferContext::Depth(quat)" :
                                       "gsys::RenderBufferContext::Depth(half)"),
            agl::TextureFormat::cTextureFormat_Depth_32, width, height, 1,
            (mFlags & Option_EnableHiZReduced) != 0 ?
                reinterpret_cast<agl::GPUMemVoidAddr*>(&buf.mHiZAddr) :
                nullptr,
            static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
        buf.mTexture1 = texture;
        buf.mDepth.setHiZBuffer(buf.mHiZAddr);
        buf.mDepth.applyTextureData(*texture);
        buf.mSampler1.applyTextureData(*texture);
        buf.mRenderBuffer.setRenderTargetDepth(&buf.mDepth);
        variation_index += program->getVariationMacros()[1].mVariationNum;
    } else {
        release(view_index, depth_flag);
        graphics_context.setDepthTestEnable(false);
        graphics_context.setDepthWriteEnable(false);
        buf.mRenderBuffer.setRenderTargetDepth(nullptr);
    }

    agl::ShaderProgram* variation = program->getVariation(variation_index);
    variation->activate(draw_context, true);

    const u64 uniform_address =
        nvnBufferGetAddress(ctx.mUniformBlock.getBufferObj()) +
        ctx.mUniformBlock.mViewStride * ctx.mUniformBlock.mViewIndex * ctx.mUniformBlock.mStride;
    ctx.mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                                 variation->getUniformBlockLocation(0), 0, ctx.mUniformBlock.mSize);

    // The pass samples the depth target of the previous resolution.
    agl::TextureSampler& sampler = ctx.mBufferData[quarter ? 1 : 0].mSampler1;
    if ((mDebugFlags & DebugFlag_LinearCopyFilter) != 0) {
        sampler.mSamplerObject.mMagFilter = 1;
        sampler.mSamplerObject.mMinFilter = 1;
        sampler.mSamplerObject.mMipFilter = 1;
    } else {
        sampler.mSamplerObject.mMagFilter = 0;
        sampler.mSamplerObject.mMinFilter = 0;
        sampler.mSamplerObject.mMipFilter = 0;
    }
    sampler.setDirtyFlag(4);
    sampler.activate(draw_context, variation->getSamplerLocation(0), -1, false);

    graphics_context.apply(draw_context);
    buf.mRenderBuffer.bind(draw_context);
    buf.mViewport.apply(draw_context, buf.mRenderBuffer);

    if ((mDebugFlags & DebugFlag_DisableReducedNLD) == 0) {
        agl::utl::VertexAttributeHolder::instance()->getQuadTriangleAttribute().activate(
            draw_context);
        const agl::IndexStream& index_stream =
            agl::utl::PrimitiveShape::instance()->getQuadTriangleIdxStream(
                agl::utl::PrimitiveShape::DrawType::Solid);
        if (index_stream.getNumIndices() != 0) {
            NVNcommandBuffer* command_buffer =
                draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
            nvnCommandBufferDrawElements(command_buffer, index_stream.getDrawPrimitive(),
                                         static_cast<NVNindexType>(index_stream.getFormat()),
                                         index_stream.getNumIndices(),
                                         nvnBufferGetAddress(index_stream.getBufferObj()));
        }
    }

    if ((flags & color_flag) != 0) {
        ctx.mValidFlags |= color_flag;
        buf.mRenderBuffer.getRenderTargetColor(0)->invalidateGPUCache(draw_context);
    }
    if ((flags & depth_flag) != 0) {
        ctx.mValidFlags |= depth_flag;
        buf.mRenderBuffer.getRenderTargetDepth()->invalidateGPUCache(draw_context);
    }
    if (!quarter)
        buf.mRenderBuffer.setRenderTargetColor(0, &buf.mColor0);
    if ((mDebugFlags & DebugFlag_DisableTextureBarrier) == 0)
        draw_context->barrierTexture(1);
}

RenderBufferContext::Context::Context() = default;

// NON_MATCHING: only the register allocation and instruction scheduling of the implicitly
// generated destructor differ; the destroyed members and their order are identical.
RenderBufferContext::Context::~Context() = default;

}  // namespace gsys
