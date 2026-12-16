#include "gsys/gsysOutline.h"

#include <basis/seadNew.h>
#include <gfx/seadViewport.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <utility/aglDynamicTextureAllocator.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "common/aglDrawContext.h"

namespace gsys {

Outline::Outline() : mDepthBuffers{} {}

// NON_MATCHING: the original calls the out-of-line agl::RenderTargetDepth destructor for the
// depth buffer member; this repository models that destructor as implicit, so its body (a tail
// call to the NVN texture destructor) is inlined instead. The same members are destroyed in the
// same order.
Outline::~Outline() {
    for (s32 i = 0; i < mDepthBuffers.size(); ++i)
        delete mDepthBuffers[i];
    mDepthBuffers.freeBuffer();
}

// NON_MATCHING: the same buffers are allocated and initialised; the compiler materialises the
// default size constants in a different order and stores the frame buffer virtual size and
// physical area as separate stores instead of one paired store.
void Outline::initialize(s32 count, sead::Heap* heap, eMode mode) {
    mMode = mode;
    if (mode != eMode_Silhouette)
        return;

    mDepthBuffers.allocBuffer(count, heap, 8);
    for (s32 i = 0; i < count; ++i)
        mDepthBuffers.pushBack(new (heap, 8) SilhouetteDepthBuffer());
}

void Outline::setSilhouetteDeptBufferSize(s32 width, s32 height, s32 index) {
    mDepthBuffers[index]->setSize(width, height);
}

void Outline::beginSilhouetteDepthBuffer(agl::DrawContext* context, s32 index) {
    mDepthBuffers[index]->begin(context);
}

// NON_MATCHING: codegen only. The zero-initialisation of the clear colour is scheduled into the
// viewport construction instead of right before the clear call, and the two independent address
// computations that the inlined render target texture application passes to the texture
// assignment are scheduled in the opposite order. The same texture, render target, viewport and
// clear calls are emitted, and the size matches the original.
void Outline::SilhouetteDepthBuffer::begin(agl::DrawContext* context) {
    mTextureData = agl::utl::DynamicTextureAllocator::instance()->alloc(
        context, sead::SafeString("OutlineDepth"), agl::TextureFormat::cTextureFormat_Depth_32,
        static_cast<u32>(mWidth), static_cast<u32>(mHeight), 1, nullptr,
        static_cast<agl::utl::DynamicTextureAllocator::AllocateType>(0), true, false);

    mRenderTargetDepth.applyTextureData(*mTextureData);
    mRenderBuffer.setRenderTargetDepth(&mRenderTargetDepth);
    mTextureSampler.applyTextureData(*mTextureData);

    mRenderBuffer.bind(context);

    const sead::Color4f clear_color(0.0f, 0.0f, 0.0f, 0.0f);

    sead::Viewport viewport(mRenderBuffer);
    viewport.apply(context, mRenderBuffer);

    mRenderBuffer.clear(context, 0, sead::FrameBuffer::cDepth, clear_color, 1.0f, 0);
}

void Outline::invalidateSilhouetteDepthBuffer(agl::DrawContext*, s32 index) {
    const auto* texture =
        static_cast<const agl::TextureDataAccessor*>(mDepthBuffers.unsafeAt(index)->mTextureData);
    if (texture->mImageAddr.mMemoryPool != nullptr)
        nvnMemoryPoolMap(static_cast<const NVNmemoryPool*>(texture->mImageAddr.mMemoryPool));
}

// NON_MATCHING: the same texture is freed; the compiler schedules the buffer load and the
// allocator load in the opposite order.
void Outline::endSilhouetteDepthBuffer(s32 index) {
    agl::TextureData* texture = mDepthBuffers.unsafeAt(index)->mTextureData;
    agl::utl::DynamicTextureAllocator::instance()->free(texture);
}

const agl::TextureSampler* Outline::getSilhouetteDepthBufferSampler(s32 index) const {
    return &mDepthBuffers[index]->mTextureSampler;
}

}  // namespace gsys
