#include <gsys/gsysRenderBufferContext.h>

#include <gfx/seadGraphicsContext.h>
#include <math/seadMathCalcCommon.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglImageFilter2D.h>
#include <utility/aglPrimitiveShape.h>
#include <utility/aglPrimitiveTexture.h>
#include <utility/aglVertexAttributeHolder.h>

#include <common/aglDrawContext.h>
#include <common/aglShaderProgram.h>
#include <gsys/gsysGBuffer.h>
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

    // The render buffer is only drawn into the depth target when it covers the same area as the
    // colour target of the screen buffer.
    if (sead::Mathu::max(static_cast<u32>(buf.mDepth.getWidth()), 1u) ==
            sead::Mathu::max(static_cast<u32>(ctx.mColor0.getWidth()), 1u) &&
        sead::Mathi::max(buf.mDepth.getMinHeight_(), static_cast<s32>(buf.mDepth.getHeight())) ==
            sead::Mathi::max(ctx.mColor0.getMinHeight_(),
                             static_cast<s32>(ctx.mColor0.getHeight()))) {
        ctx.mRenderBuffer0.setRenderTargetDepth(&buf.mDepth);
    }
    buf.mDepth.setHiZBuffer((mFlags & Option_EnableHiZ) != 0 ? buf.mHiZAddr :
                                                               agl::GPUMemAddrBase());

    agl::TextureData* color_texture = nullptr;
    if ((ctx.mFlags & Context::Flag_ColorTarget) != 0) {
        const agl::TextureFormat format = (ctx.mFlags & Context::Flag_ColorTargetRGBA8) != 0 ?
                                              agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm :
                                              mColorFormat;
        if ((flags & AllocFlag_ShareImage) != 0) {
            ctx.mTexture1.initialize_(agl::TextureType::cTextureType_2D, format, width, height, 1,
                                      1, static_cast<agl::TextureAttribute>(2),
                                      static_cast<agl::MultiSampleType>(0), true);
            const agl::detail::Surface& context_texture_surface =
                static_cast<const agl::TextureDataAccessor*>(&ctx.mTexture1)->mSurface;
            const agl::detail::Surface& color_surface =
                static_cast<const agl::TextureDataAccessor*>(
                    static_cast<const agl::TextureData*>(&ctx.mColor0))
                    ->mSurface;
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

    if ((flags & AllocFlag_Clear) == 0) {
        ctx.mFlags = (ctx.mFlags & ~(Context::Flag_Allocated | Context::Flag_Cleared)) |
                     Context::Flag_Allocated;
        return;
    }
    ctx.mFlags |= Context::Flag_Allocated | Context::Flag_Cleared;

    // The colour target is only cleared when the colour copy of the previous buffer is not drawn.
    u32 clear_flag = sead::FrameBuffer::cDepth;
    if (((flags & AllocFlag_CopyColor) == 0 || color_texture == nullptr) &&
        (flags & AllocFlag_ClearColor) != 0) {
        clear_flag |= sead::FrameBuffer::cColor;
    }

    if ((mDebugFlags & DebugFlag_SlowClear) != 0) {
        buf.mRenderBuffer.clear(draw_context, 0, clear_flag, clear_color, 1.0f, 0);
    } else {
        const sead::Viewport viewport(buf.mRenderBuffer);
        buf.mRenderBuffer.fastClear(draw_context, 0, clear_flag, clear_color, 1.0f, 0, viewport,
                                    true);
    }

    if (color_texture == nullptr || (flags & AllocFlag_CopyColor) == 0)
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
        sampler.mSamplerObject.mMipFilter = 0;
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

// NON_MATCHING: the same calls are made with the same arguments in the same order; the code
// differs only in register allocation, in which values the compiler spills and rematerializes and
// in the scheduling of the uniform block field reads.
void RenderBufferContext::updateNLD(agl::DrawContext* draw_context, s32 view_index,
                                    agl::TextureFormat format, bool edge_adjust) {
    Context& ctx = getContext(view_index);
    BufferData& buf = ctx.mBufferData[0];

    agl::ShaderProgram* program = ShaderHolder::instance()->getArchive().getShaderProgram(3);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setBlendEnableMask(0);
    graphics_context.setColorMask(edge_adjust ? 0xff : 0xf);
    graphics_context.apply(draw_context);

    const sead::BoundBox2f& physical_area = buf.mRenderBuffer.getPhysicalArea();
    const u32 width = static_cast<u32>(physical_area.getSizeX());
    const u32 height = static_cast<u32>(physical_area.getSizeY());

    s32 variation_index = program->getVariationMacros()[0].mVariationNum;
    if ((ctx.mFlags & Context::Flag_Perspective) != 0)
        variation_index += program->getVariationMacros()[2].mVariationNum;

    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();
    buf.mTexture2 = allocator->alloc(
        draw_context, sead::SafeString("gsys::RenderBufferContext::NLD"), format, width, height, 1,
        nullptr, static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
    buf.mColor1.applyTextureData(*buf.mTexture2);
    buf.mSampler2.applyTextureData(*buf.mTexture2);
    buf.mSampler3.applyTextureData(*buf.mTexture2);
    buf.mRenderBuffer.setRenderTargetColor(0, &buf.mColor1);

    if (edge_adjust) {
        variation_index += program->getVariationMacros()[4].mVariationNum;

        ctx.mNLDEdgeAdjustTexture = allocator->alloc(
            draw_context, sead::SafeString("gsys::RenderBufferContext::EdgeAdjust"),
            agl::TextureFormat::cTextureFormat_R8_G8_uNorm, width, height, 1, nullptr,
            static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
        ctx.mNLDBlurAdjustTexture = allocator->alloc(
            draw_context, sead::SafeString("gsys::RenderBufferContext::BlurAdjust"),
            agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm, width >> 1, height >> 1, 1,
            nullptr, static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);

        ctx.mColor3.applyTextureData(*ctx.mNLDEdgeAdjustTexture);
        ctx.mSampler3.applyTextureData(*ctx.mNLDEdgeAdjustTexture);
        ctx.mColor4.applyTextureData(*ctx.mNLDBlurAdjustTexture);
        ctx.mSampler4.applyTextureData(*ctx.mNLDBlurAdjustTexture);

        // The edge adjust texture is the second colour target of the pass.
        buf.mRenderBuffer.setRenderTargetColor(1, &ctx.mColor3);
        ctx.mValidFlags |= Context::ValidFlag_NLDEdgeAdjust;
    } else {
        // The edge and blur adjust samplers of the pass read the primitive textures when the pass
        // does not draw the adjust textures.
        ctx.mSampler3.applyTextureData(
            agl::utl::PrimitiveTexture::instance()->getTextureSampler(17)->getTextureData());
        ctx.mSampler4.applyTextureData(
            agl::utl::PrimitiveTexture::instance()->getTextureSampler(2)->getTextureData());
    }

    buf.mRenderBuffer.bind(draw_context);
    buf.mViewport.apply(draw_context, buf.mRenderBuffer);

    agl::ShaderProgram* variation = program->getVariation(variation_index);
    variation->activate(draw_context, true);

    buf.mSampler1.activate(draw_context, variation->getSamplerLocation(0), -1, false);
    getContext(view_index)
        .mBufferData[1]
        .mSampler2.activate(draw_context, variation->getSamplerLocation(2), -1, false);

    const agl::UniformBlockLocation& block_location = variation->getUniformBlockLocation(0);
    const u64 uniform_address =
        nvnBufferGetAddress(ctx.mUniformBlock.getBufferObj()) +
        ctx.mUniformBlock.mViewStride * ctx.mUniformBlock.mViewIndex * ctx.mUniformBlock.mStride;
    ctx.mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                                 block_location, 0, ctx.mUniformBlock.mSize);

    agl::utl::VertexAttributeHolder::instance()->getQuadTriangleAttribute().activate(draw_context);

    if ((mDebugFlags & DebugFlag_DisableNLD) == 0) {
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

    buf.mColor1.invalidateGPUCache(draw_context);

    // The blur adjust pass blurs the edge adjust texture into the blur adjust texture of the half
    // resolution buffer.
    if ((ctx.mRenderFlags & Context::RenderFlag_NLDBlurAdjust) != 0 &&
        (ctx.mValidFlags & Context::ValidFlag_NLDEdgeAdjust) != 0) {
        BufferData& half_buf = ctx.mBufferData[1];
        half_buf.mRenderBuffer.setRenderTargetColor(0, &ctx.mColor4);
        half_buf.mRenderBuffer.bind(draw_context);
        const sead::Viewport viewport(half_buf.mRenderBuffer);
        viewport.apply(draw_context, half_buf.mRenderBuffer);

        sead::GraphicsContext graphics_context;
        graphics_context.setDepthTestEnable(false);
        graphics_context.setDepthWriteEnable(false);
        graphics_context.setBlendEnableMask(0);
        graphics_context.apply(draw_context);

        agl::ShaderProgram* blur_variation =
            ShaderHolder::instance()->getArchive().getShaderProgram(4)->getVariation(6);
        blur_variation->activate(draw_context, true);

        ctx.mSampler3.activate(draw_context, blur_variation->getSamplerLocation(1), -1, false);

        const agl::UniformBlockLocation& blur_block_location =
            blur_variation->getUniformBlockLocation(0);
        const u64 blur_uniform_address = nvnBufferGetAddress(ctx.mUniformBlock.getBufferObj()) +
                                         ctx.mUniformBlock.mViewStride *
                                             ctx.mUniformBlock.mViewIndex *
                                             ctx.mUniformBlock.mStride;
        ctx.mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&blur_uniform_address),
                                     blur_block_location, 0, ctx.mUniformBlock.mSize);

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

        half_buf.mRenderBuffer.setRenderTargetColor(0, &half_buf.mColor0);
        ctx.mValidFlags |= Context::ValidFlag_NLDBlurAdjust;
    }

    // The normalized linear depth pass is over, so the buffer keeps its own colour target.
    buf.mRenderBuffer.setRenderTargetColor(0, &buf.mColor0);
    buf.mRenderBuffer.setRenderTargetColor(1, nullptr);
    ctx.mValidFlags |= Context::ValidFlag_FullColor;

    // The normalized linear depth colour target takes the last colour target slot of the G-Buffer
    // render buffer unless the shadow buffer of the G-Buffer is rendered.
    if ((ctx.mGBuffer->mResolutionData[static_cast<s32>(GBuffer::Resolution::Full)]
             .mRenderingFlags &
         (1 << static_cast<s32>(GBuffer::BufferType::Shadow))) == 0) {
        ctx.mGBuffer->setRenderTargetColor(GBuffer::Resolution::Full, 7, &buf.mColor1, 0xf0000000);
    }

    if ((mDebugFlags & DebugFlag_DisableTextureBarrier) == 0)
        draw_context->barrierTexture(1);
}

void RenderBufferContext::release(s32 view_index, u32 flags) {
    Context& ctx = getContext(view_index);
    ctx.mValidFlags &= ~flags;

    if ((flags & Context::ValidFlag_FullColor) != 0) {
        agl::utl::DynamicTextureAllocator* allocator =
            agl::utl::DynamicTextureAllocator::instance();
        BufferData& buf = ctx.mBufferData[0];
        if (buf.mTexture2 != nullptr) {
            allocator->free(buf.mTexture2);
            buf.mTexture2 = nullptr;
        }
        if (ctx.mNLDEdgeAdjustTexture != nullptr) {
            allocator->free(ctx.mNLDEdgeAdjustTexture);
            ctx.mNLDEdgeAdjustTexture = nullptr;
            ctx.mValidFlags &= ~Context::ValidFlag_NLDEdgeAdjust;
        }
        if (ctx.mNLDBlurAdjustTexture != nullptr) {
            allocator->free(ctx.mNLDBlurAdjustTexture);
            ctx.mNLDBlurAdjustTexture = nullptr;
            ctx.mValidFlags &= ~Context::ValidFlag_NLDBlurAdjust;
        }
    }

    if ((flags & Context::ValidFlag_HalfColor) != 0 && ctx.mBufferData[1].mTexture2 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(ctx.mBufferData[1].mTexture2);
        ctx.mBufferData[1].mTexture2 = nullptr;
    }
    if ((flags & Context::ValidFlag_HalfDepth) != 0 && ctx.mBufferData[1].mTexture1 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(ctx.mBufferData[1].mTexture1);
        ctx.mBufferData[1].mTexture1 = nullptr;
        ctx.mBufferData[1].mHiZAddr.invalidate();
    }
    if ((flags & Context::ValidFlag_QuarterColor) != 0 && ctx.mBufferData[2].mTexture2 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(ctx.mBufferData[2].mTexture2);
        ctx.mBufferData[2].mTexture2 = nullptr;
    }
    if ((flags & Context::ValidFlag_QuarterDepth) != 0 && ctx.mBufferData[2].mTexture1 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(ctx.mBufferData[2].mTexture1);
        ctx.mBufferData[2].mTexture1 = nullptr;
        ctx.mBufferData[2].mHiZAddr.invalidate();
    }

    // The flags of the reduced buffer passes also release the half resolution colour target.
    if ((flags & Context::ValidFlag_QuarterBuffers) != 0 &&
        ctx.mBufferData[1].mTexture0 != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(ctx.mBufferData[1].mTexture0);
        ctx.mBufferData[1].mTexture0 = nullptr;
    }

    if ((flags & Context::ValidFlag_GBufferAlbedo) != 0 &&
        (ctx.mValidFlags & Context::ValidFlag_GBufferAlbedo) == 0) {
        ctx.mGBuffer->invalidate(GBuffer::Resolution::Full, GBuffer::BufferType::Albedo);
    }
    if ((flags & Context::ValidFlag_GBufferNormal) != 0 &&
        (ctx.mValidFlags & Context::ValidFlag_GBufferNormal) == 0) {
        ctx.mGBuffer->invalidate(GBuffer::Resolution::Full, GBuffer::BufferType::Normal);
    }
    if ((flags & Context::ValidFlag_GBufferMaterialId) != 0 &&
        (ctx.mValidFlags & Context::ValidFlag_GBufferMaterialId) == 0) {
        ctx.mGBuffer->invalidate(GBuffer::Resolution::Full, GBuffer::BufferType::MaterialId);
    }
    if ((flags & Context::ValidFlag_GBufferEmission) != 0 &&
        (ctx.mValidFlags & Context::ValidFlag_GBufferEmission) == 0) {
        ctx.mGBuffer->invalidate(GBuffer::Resolution::Full, GBuffer::BufferType::Emission);
    }
    if ((flags & Context::ValidFlag_GBufferShadow) != 0 &&
        (ctx.mValidFlags & Context::ValidFlag_GBufferShadow) == 0) {
        ctx.mGBuffer->invalidate(GBuffer::Resolution::Full, GBuffer::BufferType::Shadow);
    }
    if ((flags & Context::ValidFlag_GBufferHalfNormal) != 0 &&
        (ctx.mValidFlags & Context::ValidFlag_GBufferHalfNormal) == 0) {
        ctx.mGBuffer->invalidate(GBuffer::Resolution::Half, GBuffer::BufferType::Normal);
    }
}

// NON_MATCHING: the same calls are made with the same arguments in the same order; the code
// differs only in instruction scheduling and in whether the compiler recomputes the address of the
// context render buffer or keeps it in a register.
void RenderBufferContext::drawBack(agl::DrawContext* draw_context, s32 view_index) {
    Context& ctx = getContext(view_index);
    if ((ctx.mFlags & (Context::Flag_ColorTarget | Context::Flag_Cleared)) !=
        (Context::Flag_ColorTarget | Context::Flag_Cleared))
        return;

    agl::ShaderProgram* variation = ShaderHolder::instance()->getArchive().getShaderProgram(4);
    if ((ctx.mFlags & Context::Flag_Gamma) != 0)
        variation = variation->getVariation(2);

    ctx.mRenderBuffer0.bind(draw_context);
    ctx.mViewport0.apply(draw_context, ctx.mRenderBuffer0);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setBlendEnableMask(0);
    graphics_context.apply(draw_context);

    variation->activate(draw_context, true);

    ctx.mBufferData[0].mSampler0.activate(draw_context, variation->getSamplerLocation(1), -1,
                                          false);

    const agl::UniformBlockLocation& block_location = variation->getUniformBlockLocation(0);
    const u64 uniform_address =
        nvnBufferGetAddress(ctx.mUniformBlock.getBufferObj()) +
        ctx.mUniformBlock.mViewStride * ctx.mUniformBlock.mViewIndex * ctx.mUniformBlock.mStride;
    ctx.mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                                 block_location, 0, ctx.mUniformBlock.mSize);

    agl::utl::VertexAttributeHolder::instance()->getQuadTriangleAttribute().activate(draw_context);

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

// NON_MATCHING: the same calls are made with the same arguments in the same order; the code
// differs only in instruction scheduling and in whether the compiler recomputes the address of the
// colour target of the full resolution buffer or keeps it in a register.
void RenderBufferContext::replaceRenderBufferToAABuffer(agl::DrawContext* draw_context,
                                                        s32 view_index) {
    Context& ctx = getContext(view_index);

    if ((mDebugFlags & DebugFlag_InvalidateAATargetCache) != 0)
        ctx.mBufferData[0].mColor0.invalidateGPUCache(draw_context);

    // The anti-aliased colour target has the format and the size of the screen buffer's colour
    // target, not those of the colour target it replaces.
    ctx.mAAColorTexture = agl::utl::DynamicTextureAllocator::instance()->alloc(
        draw_context, sead::SafeString("gsys::RenderBuffer::color(AA)"),
        ctx.mColor0.getTextureFormat(),
        sead::Mathu::max(static_cast<u32>(ctx.mBufferData[0].mColor0.getWidth()), 1u),
        sead::Mathi::max(ctx.mBufferData[0].mColor0.getMinHeight_(),
                         static_cast<s32>(ctx.mBufferData[0].mColor0.getHeight())),
        1, nullptr, static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
    ctx.mBufferData[0].mColor0.applyTextureData(*ctx.mAAColorTexture);
}

void RenderBufferContext::releaseAABuffer(s32 view_index) {
    Context& ctx = getContext(view_index);
    if (ctx.mAAColorTexture == nullptr)
        return;

    ctx.mBufferData[0].mSampler0.applyTextureData(ctx.mBufferData[0].mColor0);
    if ((getContext(view_index).mFlags & Context::Flag_ColorTarget) == 0)
        return;

    if (ctx.mBufferData[0].mTexture0 != nullptr)
        agl::utl::DynamicTextureAllocator::instance()->free(ctx.mBufferData[0].mTexture0);
    ctx.mBufferData[0].mTexture0 = ctx.mAAColorTexture;
    ctx.mAAColorTexture = nullptr;
}

// NON_MATCHING: the same calls are made with the same arguments in the same order; the code
// differs only in instruction scheduling, namely the order of the uniform block field reads and of
// the index stream reads around the draw.
void RenderBufferContext::updateHalfBuffer(agl::DrawContext* draw_context, s32 view_index) {
    Context& ctx = getContext(view_index);
    BufferData& buf = ctx.mBufferData[1];

    if (buf.mTexture0 == nullptr) {
        agl::utl::DynamicTextureAllocator* allocator =
            agl::utl::DynamicTextureAllocator::instance();
        const sead::BoundBox2f& physical_area = buf.mRenderBuffer.getPhysicalArea();
        const u32 width = static_cast<u32>(physical_area.getSizeX());
        const u32 height = static_cast<u32>(physical_area.getSizeY());

        buf.mTexture0 = allocator->alloc(
            draw_context, sead::SafeString("gsys::RenderBuffer::color(half)"), mHalfColorFormat,
            width, height, 1, nullptr,
            static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
        buf.mColor0.applyTextureData(*buf.mTexture0);
        buf.mSampler0.applyTextureData(*buf.mTexture0);
        // The half resolution buffer only renders the colour target.
        buf.mRenderBuffer.setRenderTargetDepth(nullptr);
    }

    ctx.mBufferData[0].mColor0.invalidateGPUCache(draw_context);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setBlendEnableMask(0);
    graphics_context.apply(draw_context);

    buf.mRenderBuffer.bind(draw_context);
    buf.mViewport.apply(draw_context, buf.mRenderBuffer);

    agl::ShaderProgram* variation =
        ShaderHolder::instance()->getArchive().getShaderProgram(4)->getVariation(3);
    variation->activate(draw_context, true);

    const agl::UniformBlockLocation& block_location = variation->getUniformBlockLocation(0);
    const u64 uniform_address =
        nvnBufferGetAddress(ctx.mUniformBlock.getBufferObj()) +
        ctx.mUniformBlock.mViewStride * ctx.mUniformBlock.mViewIndex * ctx.mUniformBlock.mStride;
    ctx.mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                                 block_location, 0, ctx.mUniformBlock.mSize);

    ctx.mBufferData[0].mSampler0.activate(draw_context, variation->getSamplerLocation(1), -1,
                                          false);

    agl::utl::VertexAttributeHolder::instance()->getQuadTriangleAttribute().activate(draw_context);

    if ((mDebugFlags & DebugFlag_DisableHalfBuffer) == 0) {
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

    buf.mColor0.invalidateGPUCache(draw_context);
}

bool RenderBufferContext::beginHalfBuffer(agl::DrawContext* draw_context, s32 view_index,
                                          bool alloc) {
    Context& ctx = getContext(view_index);
    if ((mFlags & Option_DisableReducedBuffer) != 0)
        return false;

    agl::RenderBuffer& render_buffer = ctx.mRenderBuffer1;
    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();

    const sead::BoundBox2f& physical_area = ctx.mBufferData[1].mRenderBuffer.getPhysicalArea();
    const u32 width = static_cast<u32>(physical_area.getSizeX());
    const u32 height = static_cast<u32>(physical_area.getSizeY());

    // The quarter resolution buffer pass reuses the second mip level of the half resolution
    // texture when the reduced buffer keeps one for it; it is only allocated when requested.
    const u32 mip_level_num = alloc && (mFlags & Option_ReducedBufferMip) != 0 ? 2 : 1;

    agl::TextureData* texture = allocator->alloc(
        draw_context, sead::SafeString("gsys::RenderBuffer::color(ReducedBuffer)"),
        mReducedBufferFormat, width, height, mip_level_num, nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
    ctx.mHalfColorTexture = texture;
    ctx.mColor1.applyTextureData(*texture);
    ctx.mSampler1.applyTextureData(*texture);
    render_buffer.setRenderTargetColor(0, &ctx.mColor1);
    render_buffer.setRenderTargetDepth(&ctx.mBufferData[1].mDepth);
    render_buffer.bind(draw_context);
    ctx.mViewport1.apply(draw_context, render_buffer);

    if ((mDebugFlags & DebugFlag_DisableReducedBufferClear) == 0) {
        render_buffer.fastClear(draw_context, 0, sead::FrameBuffer::cColor,
                                mReducedBufferClearColor, 1.0f, 0, ctx.mViewport1, true);
    }
    return true;
}

bool RenderBufferContext::beginQuarterBuffer(agl::DrawContext* draw_context, s32 view_index) {
    Context& ctx = getContext(view_index);
    if ((mFlags & Option_DisableReducedBuffer) != 0)
        return true;

    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();

    if ((mFlags & Option_ReducedBufferMip) != 0) {
        // The quarter resolution buffer is the second mip level of the half resolution texture.
        ctx.mQuarterColorTexture = ctx.mHalfColorTexture;
        ctx.mColor2.applyTextureData(*ctx.mQuarterColorTexture, 1, 0);
        ctx.mSampler2.mSamplerObject.mLodClampMin = 1.0f;
        ctx.mSampler2.setDirtyFlag(8);
        ctx.mSampler2.mSamplerObject.mLodClampMax = 1.0f;
        ctx.mSampler2.setDirtyFlag(8);
    } else {
        const sead::BoundBox2f& physical_area = ctx.mBufferData[1].mRenderBuffer.getPhysicalArea();
        const u32 width = static_cast<u32>(physical_area.getHalfSizeX());
        const u32 height = static_cast<u32>(physical_area.getHalfSizeY());

        agl::TextureData* texture = allocator->alloc(
            draw_context, sead::SafeString("gsys::RenderBuffer::color(ReduceBuffer)"),
            agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm, width, height, 1, nullptr,
            static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
        ctx.mQuarterColorTexture = texture;
        ctx.mColor2.applyTextureData(*texture);
        ctx.mSampler2.mSamplerObject.mLodClampMin = 0.0f;
        ctx.mSampler2.setDirtyFlag(8);
        ctx.mSampler2.mSamplerObject.mLodClampMax = 0.0f;
        ctx.mSampler2.setDirtyFlag(8);
    }

    agl::RenderBuffer& render_buffer = ctx.mRenderBuffer2;
    ctx.mSampler2.applyTextureData(*ctx.mQuarterColorTexture);
    render_buffer.setRenderTargetColor(0, &ctx.mColor2);
    render_buffer.setRenderTargetDepth(nullptr);
    render_buffer.bind(draw_context);
    ctx.mViewport2.apply(draw_context, render_buffer);
    render_buffer.fastClear(draw_context, 0, sead::FrameBuffer::cColor, mReducedBufferClearColor,
                            1.0f, 0, ctx.mViewport2, true);
    return true;
}

// NON_MATCHING: the same calls are made with the same arguments in the same order; the code
// differs only in register allocation and instruction scheduling, namely the order in which the
// uniform block fields and the fields of the index stream are read around the draw call.
void RenderBufferContext::endQuarterBuffer(agl::DrawContext* draw_context, s32 view_index) {
    if ((mFlags & Option_DisableReducedBuffer) != 0)
        return;

    Context& ctx = getContext(view_index);
    ctx.mRenderBuffer2.getRenderTargetColor(0)->invalidateGPUCache(draw_context);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setBlendEnableMask(0);

    agl::ShaderProgram* program = ShaderHolder::instance()->getArchive().getShaderProgram(4);

    ctx.mRenderBuffer1.setRenderTargetColor(0, &ctx.mColor1);
    ctx.mRenderBuffer1.setRenderTargetDepth(&ctx.mBufferData[1].mDepth);
    ctx.mRenderBuffer1.bind(draw_context);
    ctx.mViewport1.apply(draw_context, ctx.mRenderBuffer1);

    graphics_context.setColorMask(0xf);
    agl::ShaderProgram* variation = program->getVariation(0);
    GraphicsContextFields& fields = reinterpret_cast<GraphicsContextFields&>(graphics_context);
    fields.mBlendTargets[0].sourceColorFactor =
        static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_ONE);
    fields.mBlendTargets[0].sourceAlphaFactor =
        static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_DST_ALPHA);
    fields.mBlendTargets[0].destinationColorFactor =
        static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_SRC_ALPHA);
    fields.mBlendTargets[0].destinationAlphaFactor =
        static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_ZERO);
    graphics_context.setBlendEnableMask(1);
    graphics_context.apply(draw_context);
    variation->activate(draw_context, true);

    const agl::UniformBlockLocation& block_location = variation->getUniformBlockLocation(0);
    const u64 uniform_address =
        nvnBufferGetAddress(ctx.mUniformBlock.getBufferObj()) +
        ctx.mUniformBlock.mViewStride * ctx.mUniformBlock.mViewIndex * ctx.mUniformBlock.mStride;
    ctx.mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                                 block_location, 0, ctx.mUniformBlock.mSize);

    ctx.mSampler2.activate(draw_context, variation->getSamplerLocation(1), -1, false);

    agl::utl::VertexAttributeHolder::instance()->getQuadTriangleAttribute().activate(draw_context);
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

    ctx.mRenderBuffer2.setRenderTargetDepth(nullptr);
    // The quarter resolution buffer shares the half resolution texture when it is a mip level of
    // it, so only an own texture is released.
    if ((mFlags & Option_ReducedBufferMip) == 0)
        agl::utl::DynamicTextureAllocator::instance()->free(ctx.mQuarterColorTexture);
}

// NON_MATCHING: the same calls are made with the same arguments in the same order; the code
// differs only in register allocation, in the stack slot of the local uniform address and in
// instruction scheduling, namely the order in which the uniform block fields and the fields of the
// index stream are read around the draw call and the shape of the edge adjust sampler selection.
void RenderBufferContext::endHalfBuffer(agl::DrawContext* draw_context, s32 view_index) {
    if ((mFlags & Option_DisableReducedBuffer) != 0)
        return;

    Context& ctx = getContext(view_index);
    ctx.mRenderBuffer1.getRenderTargetColor(0)->invalidateGPUCache(draw_context);

    BufferData& buf = ctx.mBufferData[0];

    agl::ShaderProgram* program = ShaderHolder::instance()->getArchive().getShaderProgram(4);

    buf.mRenderBuffer.bind(draw_context);
    buf.mViewport.apply(draw_context, buf.mRenderBuffer);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setBlendEnableMask(0);
    graphics_context.setColorMask(7);

    const bool edge_adjust = (ctx.mValidFlags & Context::ValidFlag_NLDEdgeAdjust) != 0;
    agl::ShaderProgram* variation;
    if ((mFlags & Option_ReducedBufferEdgeAdjust) != 0)
        variation = program->getVariation(4 + static_cast<s32>(edge_adjust));
    else
        variation = program->getVariation(0);

    if ((mFlags & Option_DisableReducedBufferBlend) == 0) {
        graphics_context.setBlendEnableMask(1);
        GraphicsContextFields& fields = reinterpret_cast<GraphicsContextFields&>(graphics_context);
        fields.mBlendTargets[0].sourceColorFactor =
            static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_ONE);
        fields.mBlendTargets[0].sourceAlphaFactor =
            static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_ONE);
        fields.mBlendTargets[0].destinationColorFactor =
            static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_SRC_ALPHA);
        fields.mBlendTargets[0].destinationAlphaFactor =
            static_cast<sead::Graphics::BlendFactor>(NVN_BLEND_FUNC_SRC_ALPHA);
    }

    graphics_context.apply(draw_context);
    variation->activate(draw_context, true);

    const agl::UniformBlockLocation& block_location = variation->getUniformBlockLocation(0);
    const u64 uniform_address =
        nvnBufferGetAddress(ctx.mUniformBlock.getBufferObj()) +
        ctx.mUniformBlock.mViewStride * ctx.mUniformBlock.mViewIndex * ctx.mUniformBlock.mStride;
    ctx.mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                                 block_location, 0, ctx.mUniformBlock.mSize);

    ctx.mSampler1.activate(draw_context, variation->getSamplerLocation(1), -1, false);
    getContext(view_index)
        .mBufferData[0]
        .mSampler2.activate(draw_context, variation->getSamplerLocation(0), -1, false);

    // The edge adjust texture is only sampled when the reduced buffer pass draws the adjust
    // texture; otherwise the pass samples the primitive texture that updateNLD() applied.
    agl::TextureSampler* adjust_sampler =
        edge_adjust ? &ctx.mSampler3 : &ctx.mBufferData[1].mSampler2;
    adjust_sampler->activate(draw_context, variation->getSamplerLocation(2), -1, false);

    agl::utl::VertexAttributeHolder::instance()->getQuadTriangleAttribute().activate(draw_context);

    if ((mDebugFlags & DebugFlag_DisableReducedBufferDraw) == 0) {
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

    ctx.mRenderBuffer1.setRenderTargetDepth(nullptr);
    agl::utl::DynamicTextureAllocator::instance()->free(ctx.mHalfColorTexture);
}

RenderBufferContext::Context::Context() = default;

// NON_MATCHING: only the register allocation and instruction scheduling of the implicitly
// generated destructor differ; the destroyed members and their order are identical.
RenderBufferContext::Context::~Context() = default;

}  // namespace gsys
