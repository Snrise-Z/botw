#include "KingSystem/Graphics/aglSSAO.h"

#include "utility/aglDynamicTextureAllocator.h"

namespace agl::sdw {

void SSAO::Parameter::postRead_() {
    mSSAO->postRead_();
}

SSAO::Context::Context() {
    mRenderBuffer.setRenderTargetColor(0, &mRenderTarget);
    mRenderBuffer.setRenderTargetDepth(nullptr);

    mOcclusionSampler.mSamplerObject.mMagFilter = 0;
    mOcclusionSampler.mSamplerObject.mMinFilter = 0;
    mOcclusionSampler.mSamplerObject.mMipFilter = 0;
    mOcclusionSampler.setDirtyFlag(4);
}

SSAO::Context::~Context() {
    if (mAoTexture != nullptr) {
        agl::utl::DynamicTextureAllocator::instance()->free(mAoTexture);
        mAoTexture = nullptr;
    }
}

// NON_MATCHING: the bound box limits are lowered to conditional selects on the integer sizes here
// and to floating-point conditional selects in the original, and the temporaries are allocated
// differently. The calls, their arguments and the write order are identical.
void SSAO::Context::allocTexture(agl::DrawContext* draw_context, agl::TextureFormat format,
                                 int width, int height, int depth, bool) {
    const f32 width_f = width;
    const f32 height_f = height;

    mRenderBuffer.setVirtualSize(sead::Vector2f(width_f, height_f));
    mRenderBuffer.setPhysicalArea(0.0f, 0.0f, width_f, height_f);

    mDepthSampler.mSamplerObject.mMagFilter = 1;
    mDepthSampler.mSamplerObject.mMinFilter = 1;
    mDepthSampler.mSamplerObject.mMipFilter = 0;
    mDepthSampler.setDirtyFlag(4);

    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();
    using AllocateType = agl::utl::DynamicTextureAllocator::AllocateType;

    if (mAoTexture != nullptr)
        allocator->free(mAoTexture);

    mAoTexture =
        allocator->alloc(draw_context, sead::SafeString("ao_buffer"), format, width, height, depth,
                         nullptr, static_cast<AllocateType>(0), true, false);

    if (mSsaoTexture == nullptr) {
        mSsaoTexture =
            allocator->alloc(draw_context, sead::SafeString("ssao_ao"), format, width, height, 1,
                             nullptr, static_cast<AllocateType>(1), true, false);
    }
}

}  // namespace agl::sdw
