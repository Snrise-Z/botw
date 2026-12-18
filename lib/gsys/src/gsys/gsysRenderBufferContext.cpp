#include <gsys/gsysRenderBufferContext.h>

#include <utility/aglDynamicTextureAllocator.h>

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

RenderBufferContext::Context::Context() = default;

// NON_MATCHING: only the register allocation and instruction scheduling of the implicitly
// generated destructor differ; the destroyed members and their order are identical.
RenderBufferContext::Context::~Context() = default;

}  // namespace gsys
