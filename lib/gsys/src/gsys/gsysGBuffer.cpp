#include <gsys/gsysGBuffer.h>

#include <gfx/seadGraphicsContext.h>
#include <math/seadBoundBox.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <utility/aglDynamicTextureAllocator.h>
#include <utility/aglPrimitiveShape.h>
#include <utility/aglVertexAttributeHolder.h>

#include <common/aglDrawContext.h>
#include <common/aglShaderProgram.h>
#include <common/aglTextureEnum.h>
#include <gfx/seadViewport.h>

#include <gsys/gsysShaderHolder.h>

#include "KingSystem/Graphics/aglIndexStream.h"
#include "KingSystem/Graphics/aglLightPrePass.h"

namespace gsys {

namespace {

/// The names the G-Buffer buffers and the pre-shading buffers are allocated under.
const char* const cBufferNames[] = {
    "GBuffer(Albedo)", "GBuffer(Normal)",     "GBuffer(MaterialID)",  "GBuffer(Emission)",
    "GBuffer(Shadow)", "PreShading(Diffuse)", "PreShading(Specular)", "PreShading(Shadow)",
    "PreShading(Fog)", "PreShading(Upscale)", "PreShading(Expand)",
};

}  // namespace

/// Whether the depth buffer the material ID mask pass renders to is cleared before the pass.
bool sClearMaterialIdMaskDepth = false;

/// The format of the depth texture the material ID mask pass allocates.
agl::TextureFormat sMaterialIdMaskFormat = agl::TextureFormat::cTextureFormat_Depth_16;

/// The depth value the material ID mask pass clears its depth buffer with.
f32 sMaterialIdMaskClearDepth = 1.0f;

GBuffer::GBuffer() {
    for (auto& mask : mMaterialIdMask)
        mask = 0xff;
}

GBuffer::~GBuffer() = default;

// NON_MATCHING: the compiler keeps an extra byte-offset induction variable for the arrays, hoists
// the base of the colour target index fields and stores those two fields with separate byte
// stores instead of one halfword store, and allocates registers differently; the switch cases and
// the values stored are identical.
void GBuffer::initialize(sead::Heap* heap) {
    for (s32 i = 0; i != 5; ++i) {
        switch (static_cast<BufferType>(i)) {
        case BufferType::Albedo:
            mBuffers[i].mFormat = agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm;
            mBuffers[i].mColorTargetIndex = 1;
            mBuffers[i].mColorTargetIndexSub = 2;
            break;
        case BufferType::Normal:
            mBuffers[i].mFormat = agl::TextureFormat::cTextureFormat_R10_G10_B10_A2_uNorm;
            mBuffers[i].mColorTargetIndex = 3;
            mBuffers[i].mColorTargetIndexSub = 4;
            break;
        case BufferType::MaterialId:
            mBuffers[i].mFormat = agl::TextureFormat::cTextureFormat_R8_uNorm;
            mBuffers[i].mReduceFilter = agl::TextureFilterType::cTextureFilterType_Nearest;
            mBuffers[i].mClearColor = sead::Color4f::cWhite;
            mBuffers[i].mFlags |= 1;
            mBuffers[i].mColorTargetIndex = 0;
            break;
        case BufferType::Emission:
            mBuffers[i].mFormat = agl::TextureFormat::cTextureFormat_R11_G11_B10_float;
            mBuffers[i].mColorTargetIndex = 5;
            break;
        case BufferType::Shadow:
            mBuffers[i].mFormat = agl::TextureFormat::cTextureFormat_R8_G8_uNorm;
            mBuffers[i].mColorTargetIndex = 7;
            break;
        }
    }

    for (s32 i = 0; i != 6; ++i) {
        agl::TextureFormat format = agl::TextureFormat::cTextureFormat_R11_G11_B10_float;
        s8 color_target_index = 3;
        switch (i) {
        case 0:
            color_target_index = 2;
            break;
        case 2:
            format = agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm;
            color_target_index = 0;
            break;
        case 3:
            color_target_index = 1;
            break;
        case 4:
            format = agl::TextureFormat::cTextureFormat_R8_uNorm;
            color_target_index = 4;
            break;
        case 5:
            format = agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm;
            color_target_index = 5;
            break;
        }
        mPreShadingBuffers[i].mFormat = format;
        mPreShadingBuffers[i].mColorTargetIndex = color_target_index;
    }

    mUniformBlock.startDeclare(2, heap);
    mUniformBlock.declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    mUniformBlock.declare_(agl::UniformBlock::Type_Vec4, 1, 0, 1);
    mUniformBlock.create(heap, 2, 1);

    mExpandSampler.mSamplerObject.mMagFilter = 0;
    mExpandSampler.mSamplerObject.mMinFilter = 0;
    mExpandSampler.mSamplerObject.mMipFilter = 0;
    mExpandSampler.setDirtyFlag(4);

    mMaterialIdExpandTexture = nullptr;

    clearRenderingFlags();
}

void GBuffer::setFormat(BufferType type, agl::TextureFormat format) {
    mBuffers[static_cast<s32>(type)].mFormat = format;
}

void GBuffer::setReduceFilter(BufferType type, agl::TextureFilterType filter) {
    mBuffers[static_cast<s32>(type)].mReduceFilter = filter;
}

void GBuffer::enableMEM2(BufferType type, bool enable) {
    Buffer& buffer = mBuffers[static_cast<s32>(type)];
    buffer.mFlags = enable ? (buffer.mFlags | 2) : (buffer.mFlags & ~2);
}

void GBuffer::setMaterialIdMask(MaterialIdMask mask, u8 value) {
    mMaterialIdMask[static_cast<s32>(mask)] = value;
}

bool GBuffer::isRendering() const {
    if ((mResolutionData[0].mRenderingFlags & cAllBufferTypes) != 0)
        return true;
    return (mResolutionData[1].mRenderingFlags & cAllBufferTypes) != 0;
}

void GBuffer::bindRenderBuffer(agl::DrawContext* draw_context, Resolution resolution) const {
    const ResolutionData& data = mResolutionData[static_cast<s32>(resolution)];
    data.mRenderBuffer.bind(draw_context);

    sead::Viewport viewport(data.mRenderBuffer);
    viewport.apply(draw_context, data.mRenderBuffer);
}

void GBuffer::invalidateGPUWriteCache(agl::DrawContext* draw_context,
                                      const sead::SafeStringBase<char>& name [[maybe_unused]],
                                      Resolution resolution) const {
    const ResolutionData& data = mResolutionData[static_cast<s32>(resolution)];
    for (s32 i = 0; i != 5; ++i) {
        if ((data.mRenderingFlags & (1u << i)) == 0)
            continue;

        agl::RenderTargetColor* target =
            data.mRenderBuffer.getRenderTargetColor(mBuffers[i].mColorTargetIndex);
        if (target != nullptr)
            target->invalidateGPUCache(draw_context);
    }
}

void GBuffer::setRenderTargetColor(Resolution resolution, s32 index, agl::RenderTargetColor* color,
                                   u32 render_option) {
    mResolutionData[static_cast<s32>(resolution)].mRenderBuffer.setRenderTargetColor(index, color);
    mOpaRenderOption |= render_option;
    mXluRenderOption |= render_option;
}

void GBuffer::swapRenderTarget() {
    agl::RenderBuffer& render_buffer = mResolutionData[0].mRenderBuffer;
    agl::RenderTargetColor* color = render_buffer.getRenderTargetColor(
        mBuffers[static_cast<s32>(BufferType::Albedo)].mColorTargetIndex);
    agl::RenderTargetColor* other = render_buffer.getRenderTargetColor(
        mBuffers[static_cast<s32>(BufferType::Emission)].mColorTargetIndex);

    render_buffer.setRenderTargetColor(
        mBuffers[static_cast<s32>(BufferType::Emission)].mColorTargetIndex, color);
    render_buffer.setRenderTargetColor(
        mBuffers[static_cast<s32>(BufferType::Albedo)].mColorTargetIndex, other);
}

void GBuffer::setClearColor(BufferType type, bool clear, const sead::Color4f& color) {
    Buffer& buffer = mBuffers[static_cast<s32>(type)];
    buffer.mFlags = clear ? (buffer.mFlags | 1) : (buffer.mFlags & ~1);
    buffer.mClearColor = color;
}

// NON_MATCHING: the texture array access is strength-reduced to a single byte-offset induction
// variable, so the loop keeps one register fewer and the arguments of the calls after it stay in
// registers instead of being spilled; the loop, the releases and the values stored are identical.
void GBuffer::beginPreShading(agl::DrawContext* draw_context, bool enable_expand) {
    for (s32 i = 0; i != cNumPreShadingBuffers; ++i) {
        const PreShadingBufferType type = static_cast<PreShadingBufferType>(i);
        Texture& texture = mPreShadingTextures[i];
        if (texture.mTextureData != nullptr) {
            agl::utl::DynamicTextureAllocator::instance()->free(texture.mTextureData);
            texture.mTextureData = nullptr;
        }

        // The light buffer of the diffuse pre-shading buffer is owned by the light pre-pass.
        if (type == PreShadingBufferType::Diffuse && mLightPrePass != nullptr) {
            mLightPrePass->release(mLightPrePassIndex);
            mLightPrePass = nullptr;
            mLightPrePassIndex = -1;
        }

        mPreShadingValidMask &= ~(1 << i);
    }

    invalidateGPUWriteCache(draw_context, sead::SafeStringBase<char>::cEmptyString,
                            Resolution::Full);
    clearMaterialID_(draw_context, Resolution::Full);
    expandMaterialID_(draw_context, Resolution::Half, MaterialIdMask::Green,
                      agl::TextureCompSel::cTextureCompSel_R);

    mResolutionData[1].mRenderBuffer.setRenderTargetColorNullAll();

    if (!enable_expand)
        return;

    const sead::BoundBox2f& physical_area = mResolutionData[1].mRenderBuffer.getPhysicalArea();
    const u32 width = static_cast<u32>(physical_area.getMax().x - physical_area.getMin().x);
    const u32 height = static_cast<u32>(physical_area.getMax().y - physical_area.getMin().y);

    const s32 expand = static_cast<s32>(PreShadingBufferType::Expand);
    agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
        draw_context, sead::SafeString("PreShading(Expand)"), mPreShadingBuffers[expand].mFormat,
        width, height, 1, nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(
            (mPreShadingBuffers[expand].mFlags >> 1) & 1),
        true, false);
    mPreShadingTextures[expand].mTextureData = texture;
    mPreShadingBuffers[expand].mRenderTargetColor.applyTextureData(
        *mPreShadingTextures[expand].mTextureData);
    mPreShadingTextures[expand].mSampler.applyTextureData(
        *mPreShadingTextures[expand].mTextureData);
    mResolutionData[1].mRenderBuffer.setRenderTargetColor(
        mPreShadingBuffers[expand].mColorTargetIndex,
        &mPreShadingBuffers[expand].mRenderTargetColor);
    mPreShadingColorMask |= 0xf << (mPreShadingBuffers[expand].mColorTargetIndex * 4);
    mPreShadingValidMask |= 1 << expand;
}

void GBuffer::forwardPreShadingStepForXlu(agl::DrawContext* draw_context, int) {
    expandMaterialID_(draw_context, Resolution::Half, MaterialIdMask::Blue,
                      agl::TextureCompSel::cTextureCompSel_R);
}

// NON_MATCHING: mShaderMode is private and the stored value 4 has no enumerator; the only
// accessor is changeShaderMode, which stores the mode byte, so the store compiles to a call.
void GBuffer::endPreShading(agl::DrawContext* draw_context) {
    invalidateGPUWriteCachePreShading(draw_context, sead::SafeStringBase<char>::cEmptyString);

    if (mMaterialIdExpandTexture != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(mMaterialIdExpandTexture);
        mMaterialIdExpandTexture = nullptr;
        draw_context->changeShaderMode(static_cast<agl::ShaderMode>(4),
                                       static_cast<agl::ShaderOptimizeType>(0));
    }

    bindRenderBuffer(draw_context, Resolution::Full);
}

void GBuffer::invalidateGPUWriteCachePreShading(agl::DrawContext* draw_context,
                                                const sead::SafeStringBase<char>&) const {
    for (s32 i = 0; i != 8; ++i) {
        agl::RenderTargetColor* target = mResolutionData[1].mRenderBuffer.getRenderTargetColor(i);
        if (target != nullptr)
            target->invalidateGPUCache(draw_context);
    }
}

// NON_MATCHING: the same instructions, calls and stores are emitted; only the temporaries that hold
// the resolution, the colour target index and the render buffer are assigned to different
// registers, and the uniform block location of the mask program is loaded after the buffer address
// query instead of before it.
void GBuffer::clearMaterialID_(agl::DrawContext* draw_context, Resolution resolution) {
    if ((mFlags & cFlagNeedsClearMaterialId) == 0)
        return;

    const s32 color_target_index =
        mBuffers[static_cast<s32>(BufferType::MaterialId)].mColorTargetIndex;
    const ResolutionData& data = mResolutionData[static_cast<s32>(resolution)];
    bindRenderBuffer(draw_context, resolution);

    // The material ID buffer is cleared by drawing a quad over it with the mask program.
    agl::ShaderProgram* program = ShaderHolder::instance()->getArchive().getShaderProgram(2);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(true);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setDepthFunc(static_cast<sead::Graphics::DepthFunc>(NVN_DEPTH_FUNC_EQUAL));
    graphics_context.setColorMask(0xf << (color_target_index * 4));
    graphics_context.setBlendEnableMask(0);
    graphics_context.apply(draw_context);

    program->activate(draw_context, true);

    const u64 uniform_address =
        nvnBufferGetAddress(mUniformBlock.getBufferObj()) +
        mUniformBlock.mViewStride * mUniformBlock.mViewIndex * mUniformBlock.mStride;
    mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                             program->getUniformBlockLocation(0), 0, mUniformBlock.mSize);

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

    data.mRenderBuffer.getRenderTargetColor(color_target_index)->invalidateGPUCache(draw_context);
    mFlags &= ~cFlagNeedsClearMaterialId;
}

// NON_MATCHING: the same instructions, calls and stores are emitted; only the temporaries that hold
// the resolution, the material ID mask, the component select and the render buffer are assigned to
// different registers, the allocation branch is laid out with the texture already present first,
// the HiZ address local is zeroed with one paired store, and the render buffer of the resolution is
// addressed again after the allocation branch instead of staying in a register.
void GBuffer::expandMaterialID_(agl::DrawContext* draw_context, Resolution resolution,
                                MaterialIdMask mask, agl::TextureCompSel comp_sel) {
    const sead::SafeString name(resolution == Resolution::Full ? "G-BufferMask" :
                                                                 "G-BufferMask(Pre)");
    ResolutionData& data = mResolutionData[static_cast<s32>(resolution)];

    if (mMaterialIdExpandTexture == nullptr) {
        const sead::BoundBox2f& physical_area = data.mRenderBuffer.getPhysicalArea();
        const u32 width = static_cast<u32>(physical_area.getSizeX());
        const u32 height = static_cast<u32>(physical_area.getSizeY());

        agl::GPUMemVoidAddr hiz_addr{};
        mMaterialIdExpandTexture = agl::utl::DynamicTextureAllocator::instance()->alloc(
            draw_context, name, sMaterialIdMaskFormat, width, height, 1, &hiz_addr,
            static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);
        mExpandDepthTarget.setHiZBuffer(agl::GPUMemAddrBase(hiz_addr));
        mExpandDepthTarget.applyTextureData(*mMaterialIdExpandTexture);
    }

    data.mRenderBuffer.setRenderTargetDepth(&mExpandDepthTarget);
    bindRenderBuffer(draw_context, resolution);

    if (sClearMaterialIdMaskDepth) {
        data.mRenderBuffer.fastClear(draw_context, 0, sead::FrameBuffer::cDepth,
                                     sead::Color4f::cWhite, sMaterialIdMaskClearDepth, 0,
                                     sead::Viewport(data.mRenderBuffer), true);
    }

    // The variation of the mask program selects which channel of the material ID texture is
    // blended into the material ID buffer; the masks that are left untouched select no variation.
    agl::ShaderProgram* program = ShaderHolder::instance()->getArchive().getShaderProgram(1);
    const s32 variation_index =
        mMaterialIdMask[static_cast<s32>(mask)] == 0xff ? 0 : static_cast<s32>(mask) + 1;
    agl::ShaderProgram* variation = program->getVariation(variation_index);
    variation->activate(draw_context, true);

    const u64 uniform_address =
        nvnBufferGetAddress(mUniformBlock.getBufferObj()) +
        mUniformBlock.mViewStride * mUniformBlock.mViewIndex * mUniformBlock.mStride;
    mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                             variation->getUniformBlockLocation(0), 0, mUniformBlock.mSize);

    mExpandSampler.applyTextureData(mResolutionData[0]
                                        .mTextures[static_cast<s32>(BufferType::MaterialId)]
                                        .mSampler.getTextureData());
    // The material ID texture is single channel, so the same channel is read for the red, green and
    // blue channels of the output, and the alpha channel is read as one.
    mExpandSampler.setCompSel(comp_sel, comp_sel, comp_sel,
                              agl::TextureCompSel::cTextureCompSel_One);
    mExpandSampler.activate(draw_context, variation->getSamplerLocation(2), -1, false);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(true);
    graphics_context.setDepthWriteEnable(true);
    graphics_context.setDepthFunc(static_cast<sead::Graphics::DepthFunc>(NVN_DEPTH_FUNC_ALWAYS));
    graphics_context.setBlendEnableMask(0);
    graphics_context.setColorMask(0);
    graphics_context.apply(draw_context);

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

    mExpandDepthTarget.invalidateGPUCache(draw_context);
}

// NON_MATCHING: the compiler keeps the loop index in a single register instead of a separate copy
// for the array addresses and schedules the buffer address, name, format and uniform block address
// computations in a different order; the loops, the calls and the values stored are identical.
void GBuffer::expand(agl::DrawContext* draw_context) {
    clearMaterialID_(draw_context, Resolution::Full);

    if (mResolutionData[1].mRenderingFlags == 0)
        return;

    invalidateGPUWriteCache(draw_context, sead::SafeStringBase<char>::cEmptyString,
                            Resolution::Full);

    mResolutionData[1].mRenderBuffer.setRenderTargetColorNullAll();
    mResolutionData[1].mRenderBuffer.setRenderTargetDepth(nullptr);

    agl::ShaderProgram* program = ShaderHolder::instance()->getArchive().getShaderProgram(0);

    sead::GraphicsContext graphics_context;
    graphics_context.setDepthTestEnable(false);
    graphics_context.setDepthWriteEnable(false);
    graphics_context.setBlendEnableMask(0);
    graphics_context.setColorMask(0);

    const sead::BoundBox2f& physical_area = mResolutionData[1].mRenderBuffer.getPhysicalArea();
    const u32 width = static_cast<u32>(physical_area.getMax().x - physical_area.getMin().x);
    const u32 height = static_cast<u32>(physical_area.getMax().y - physical_area.getMin().y);

    s32 variation_index = 0;
    for (s32 i = 0; i != 5; ++i) {
        if ((mResolutionData[1].mRenderingFlags & (1 << i)) == 0)
            continue;

        // The shadow buffer is not part of the variation the expand shader selects the pass with.
        if (i < 4)
            variation_index += program->getVariationMacros()[i].mVariationNum;

        agl::TextureData* texture = agl::utl::DynamicTextureAllocator::instance()->alloc(
            draw_context, sead::SafeString(cBufferNames[i]),
            mResolutionData[0].mTextures[i].mSampler.getTextureData().getTextureFormat(), width,
            height, 1, nullptr, static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0),
            true, false);
        mResolutionData[1].mTextures[i].mTextureData = texture;
        mBuffers[i].mRenderTargetColor.applyTextureData(*texture);
        mResolutionData[1].mRenderBuffer.setRenderTargetColor(mBuffers[i].mColorTargetIndex,
                                                              &mBuffers[i].mRenderTargetColor);
        const u32 color_mask = 0xf << (mBuffers[i].mColorTargetIndex * 4);
        graphics_context.setColorMask((graphics_context.getColorMask() & ~color_mask) + color_mask);
        mResolutionData[1].mTextures[i].mSampler.applyTextureData(*texture);
    }

    agl::ShaderProgram* variation = program->getVariation(variation_index);
    variation->activate(draw_context, true);

    // The GPU address of the view the block is bound to is passed on by pointer.
    const u64 uniform_address =
        nvnBufferGetAddress(mUniformBlock.getBufferObj()) +
        mUniformBlock.mViewStride * mUniformBlock.mViewIndex * mUniformBlock.mStride;
    mUniformBlock.setUniform(draw_context, reinterpret_cast<u64>(&uniform_address),
                             variation->getUniformBlockLocation(0), 0, mUniformBlock.mSize);

    for (s32 i = 0; i != 5; ++i) {
        if ((mResolutionData[1].mRenderingFlags & (1 << i)) == 0)
            continue;

        mResolutionData[0].mTextures[i].mSampler.activate(
            draw_context, variation->getSamplerLocation(i), -1, false);
    }

    bindRenderBuffer(draw_context, Resolution::Half);
    graphics_context.apply(draw_context);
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

    invalidateGPUWriteCache(draw_context, sead::SafeStringBase<char>::cEmptyString,
                            Resolution::Half);

    // The expand pass rendered into the G-Buffer buffer render targets; point them back at the
    // full resolution textures.
    for (s32 i = 0; i != 5; ++i) {
        if ((mResolutionData[1].mRenderingFlags & (1 << i)) == 0)
            continue;

        mBuffers[i].mRenderTargetColor.applyTextureData(
            *mResolutionData[0].mTextures[i].mTextureData);
    }
}

void GBuffer::beginDeferredShading(agl::DrawContext* draw_context, MaterialIdMask mask,
                                   agl::TextureCompSel comp_sel) {
    mResolutionData[0].mRenderBuffer.setRenderTargetColorNullAll();
    mResolutionData[0].mRenderBuffer.setRenderTargetColor(0, &mDeferredShadingColorTarget);
    mResolutionData[0].mRenderBuffer.setRenderTargetDepth(nullptr);

    if ((mResolutionData[0].mRenderingFlags & (1 << static_cast<s32>(BufferType::MaterialId))) !=
        0) {
        expandMaterialID_(draw_context, Resolution::Full, mask, comp_sel);
    } else {
        bindRenderBuffer(draw_context, Resolution::Full);
    }
}

void GBuffer::invalidatePreShading(PreShadingBufferType type) {
    const s32 index = static_cast<s32>(type);
    if (mPreShadingTextures[index].mTextureData != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(
            mPreShadingTextures[index].mTextureData);
        mPreShadingTextures[index].mTextureData = nullptr;
    }

    // The light buffer of the diffuse pre-shading buffer is owned by the light pre-pass.
    if (index == static_cast<s32>(PreShadingBufferType::Diffuse) && mLightPrePass != nullptr) {
        mLightPrePass->release(mLightPrePassIndex);
        mLightPrePass = nullptr;
        mLightPrePassIndex = -1;
    }

    mPreShadingValidMask &= ~(1 << index);
}

// NON_MATCHING: the compiler strength-reduces the texture array access of the pre-shading loop to
// a single moving pointer where the original multiplies the loop index by the size of a texture,
// so that loop keeps one register fewer and the register allocation of the whole function
// differs; the loops, the calls and the values stored are identical.
void GBuffer::invalidate() {
    for (s32 i = 0; i != 2; ++i) {
        for (s32 j = 0; j != 5; ++j)
            invalidate(static_cast<Resolution>(i), static_cast<BufferType>(j));
    }

    for (s32 i = 0; i != cNumPreShadingBuffers; ++i)
        invalidatePreShading(static_cast<PreShadingBufferType>(i));
}

void GBuffer::invalidate(Resolution resolution, BufferType type) {
    ResolutionData& data = mResolutionData[static_cast<s32>(resolution)];
    Texture& texture = data.mTextures[static_cast<s32>(type)];
    if (texture.mTextureData != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(texture.mTextureData);
        texture.mTextureData = nullptr;
    }

    data.mRenderingFlags &= ~(1u << static_cast<s32>(type));
}

// The debug texture page entry itself is empty in the release build, so the name of every buffer
// that is being rendered is only formatted and then dropped.
void GBuffer::entryToDebugTexturePage(agl::DrawContext*, s32, const agl::utl::DebugTexturePage*) {
    for (s32 r = 0; r != 2; ++r) {
        for (s32 i = 0; i != 5; ++i) {
            if ((mResolutionData[r].mRenderingFlags & (1 << i)) != 0) {
                sead::FormatFixedSafeString<32>("%s%s", cBufferNames[i], r == 0 ? "" : "(Half)");
            }
        }
    }
}

void GBuffer::entryToDebugTexturePagePreShading(agl::DrawContext*, s32,
                                                const agl::utl::DebugTexturePage*) {}

}  // namespace gsys
