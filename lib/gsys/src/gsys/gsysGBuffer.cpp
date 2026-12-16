#include <gsys/gsysGBuffer.h>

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

}  // namespace gsys
