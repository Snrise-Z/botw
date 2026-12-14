#include "gsys/gsysOutline.h"

#include <basis/seadNew.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <utility/aglDynamicTextureAllocator.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"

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
