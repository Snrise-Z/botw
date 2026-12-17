#include <gsys/gsysGBuffer.h>

#include <common/aglDrawContext.h>
#include <gfx/seadViewport.h>

namespace gsys {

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
            mBuffers[i].mReduceFilter = 0;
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

}  // namespace gsys
