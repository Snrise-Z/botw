#include "KingSystem/Graphics/gsysCopyLayerTexture.h"

#include <common/aglGPUMemBlock.h>
#include <detail/aglPrivateResource.h>
#include <gsys/gsysORUtil.h>

#include "KingSystem/Graphics/aglTextureDataAccessor.h"

namespace gsys {

namespace {

/// The agl texture format each layer format is stored in.
const agl::TextureFormat cTextureFormats[] = {
    agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm,
    agl::TextureFormat::cTextureFormat_R10_G10_B10_A2_uNorm,
    agl::TextureFormat::cTextureFormat_BC1_uNorm,
    agl::TextureFormat::cTextureFormat_BC3_uNorm,
};

}  // namespace

CopyLayerTexture::CopyLayerTexture() {}

CopyLayerTexture::~CopyLayerTexture() {
    if (mGPUMemAddr.isValid())
        mGPUMemAddr.deleteGPUMemBlock();
}

void CopyLayerTexture::setLayer(Layer* layer) {
    if (mLayer == layer)
        return;

    if (mLayer)
        mLayer->mCopyLayerTexture = nullptr;

    if (layer) {
        if (layer->mCopyLayerTexture)
            layer->mCopyLayerTexture->mLayer = nullptr;
        layer->mCopyLayerTexture = this;
    }

    mLayer = layer;
}

// NON_MATCHING: the original copies the device posture and depth range as one 8-byte chunk
// followed by the remaining depth range value; ours copies the three values separately.
void CopyLayerTexture::adjustTrimViewportToLayer() {
    if (mLayer)
        mTrimViewport = mLayer->mViewport;
}

// NON_MATCHING: the compiler assigns the temporary GPUMemAddrBase and the temporary GPUMemVoidAddr
// passed to setImagePtr to two separate stack slots instead of reusing one slot, which also
// shifts the saved registers and the Vector2f temporary, and it stores the address fields
// interleaved rather than together; the calls, their order and the arguments are identical.
void CopyLayerTexture::initialize(u32 width, u32 height, Format format, sead::Heap* heap) {
    mTextureData.initialize_(
        agl::TextureType::cTextureType_2D, cTextureFormats[static_cast<u32>(format)], width, height,
        1, 1, static_cast<agl::TextureAttribute>(0), static_cast<agl::MultiSampleType>(0), true);

    const auto* texture = static_cast<const agl::TextureDataAccessor*>(&mTextureData);
    const u32 storage_size = texture->mSurface.mStorageSize;
    auto* mem_block = new (heap, 8) agl::GPUMemBlock<u8>;
    mem_block->allocBuffer_(storage_size, heap, 0x2000, agl::MemoryAttribute::Default);

    mGPUMemAddr = agl::GPUMemAddrBase(*mem_block, 0);
    mGPUMemAddr.flushCPUCache(texture->mSurface.mStorageSize);
    mTextureData.setImagePtr(mGPUMemAddr.getVoidAddr(), 0);

    const sead::Vector2f size(width, height);
    setUp_(size, size);

    // The original queries the format here even though the debug page always holds one texture.
    mTextureData.isCompressedFormat();

    sead::Heap* const debug_heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    mDebugTexturePage.setUp(1, "CopyLayerTexture", debug_heap);
    ORUtil::setNodeMeta(this, ORUtil::Category::Renderer, "rndr_FaderLayer", debug_heap);
}

}  // namespace gsys
