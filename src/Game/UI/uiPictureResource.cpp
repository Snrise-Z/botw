#include "Game/UI/uiPictureResource.h"

#include <basis/seadNew.h>
#include <common/aglGPUMemAddr.h>
#include <common/aglGPUMemBlock.h>
#include <common/aglTextureData.h>
#include <utility/aglTextureDataInitializerRAW.h>
#include <utility/aglTextureTileConverter.h>

// nnsdk ships an older nn/image.h that comes first in the include path and shadows the game's
// header, so pull the game's header in by path.
#include "../../../lib/NintendoSDK/include/nn/image.h"

#include "KingSystem/Graphics/aglGPUMemAddrBase.h"
#include "KingSystem/System/OverlayArenaSystem.h"
#include "KingSystem/System/UI/euiDynamicCapturePane.h"

namespace uking::ui {

PictureResource::PictureResource() = default;

PictureResource::~PictureResource() {
    releaseTextureSlot0();
    releaseTextureSlot1();
}

bool PictureResource::decodeJpegToTexture(s32 decode_param) {
    return decodeJpegIntoSlot(decode_param, false);
}

bool PictureResource::decodeJpegToTextureSlot1(s32 decode_param) {
    return decodeJpegIntoSlot(decode_param, true);
}

void PictureResource::releaseTextureSlot0() {
    mHasTextureSlot0 = false;

    if (!mTextureData0)
        return;

    mTextureSlot0.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);

    // The texture's image address is protected in agl, so view the fields through an accessor. Its
    // GPUMemVoidAddr is laid out like the GPUMemAddrBase that owns (and can free) the block.
    auto* texture = static_cast<agl::TextureDataAccessor*>(mTextureData0);
    const agl::GPUMemAddrBase addr(
        reinterpret_cast<const agl::GPUMemAddrBase&>(texture->mImageAddr), 0);
    addr.deleteGPUMemBlock();

    delete mTextureData0;
    mTextureData0 = nullptr;
}

void PictureResource::releaseTextureSlot1() {
    mHasTextureSlot1 = false;

    if (!mTextureData1)
        return;

    mTextureSlot1.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);

    auto* texture = static_cast<agl::TextureDataAccessor*>(mTextureData1);
    const agl::GPUMemAddrBase addr(
        reinterpret_cast<const agl::GPUMemAddrBase&>(texture->mImageAddr), 0);
    addr.deleteGPUMemBlock();

    delete mTextureData1;
    mTextureData1 = nullptr;
}

// NON_MATCHING: register allocation and instruction scheduling differ (the work-buffer size, the
// decoded texture size and the GPU memory alignment end up in different registers, and the
// allocatable-size check is ordered differently), and the original also keeps the dead
// default-value stores of the not-yet-constructed GPU address on the tryAllocBuffer failure path.
// The stack frame is 0xe0 instead of 0x100 because the pinned nn::image header only declares the
// first 0x38 bytes of nn::image::JpegDecoder (the 0x50-byte EXIF tail is missing). All calls,
// checks and results are identical.
bool PictureResource::decodeJpegIntoSlot(s32 decode_param, bool slot1) {
    if (slot1)
        releaseTextureSlot1();
    else
        releaseTextureSlot0();

    nn::image::JpegDecoder decoder;
    decoder.SetImageData(getRawData(), getRawSize());

    if (!slot1)
        decoder.SetResolutionDenominator(decode_param);

    if (decoder.Analyze() != nn::image::OK)
        return false;

    const s64 work_buffer_size = decoder.GetAnalyzedWorkBufferSize();
    const nn::image::Dimension dimension = decoder.GetAnalyzedDimension();
    const u32 byte_size = agl::TextureTileConverter::calcByteSize(
        agl::TextureType::cTextureType_2D, agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB,
        dimension.width, dimension.height, 1, 1, agl::TextureTileConverter::cMode_Tiled);

    sead::Heap* heap = ksys::OverlayArenaSystem::instance()->getJpegHeap();
    if (!heap)
        return false;

    if (heap->getMaxAllocatableSize(8) < static_cast<size_t>(work_buffer_size))
        return false;

    u8* work_buffer = sead::AllocBuffer(work_buffer_size, heap, 0x10);
    if (!work_buffer)
        return false;

    // Slot 1 allocates from the end of the heap (a negative alignment), slot 0 from the start.
    const s32 alignment = slot1 ? -0x2000 : 0x2000;

    heap = ksys::OverlayArenaSystem::instance()->getJpegHeap();
    if (!heap || heap->getMaxAllocatableSize(8) < byte_size) {
        delete[] work_buffer;
        return false;
    }

    auto* memory_block = new (heap, 8) agl::GPUMemBlock<u8>;
    if (!memory_block->tryAllocBuffer_(byte_size, heap, alignment,
                                       agl::MemoryAttribute::CpuCached)) {
        delete[] work_buffer;
        return false;
    }

    agl::GPUMemAddrBase addr(*memory_block, 0);
    if (!addr.isValid()) {
        delete[] work_buffer;
        return false;
    }

    const nn::image::JpegStatus result =
        decoder.Decode(addr.getAlignmentAddress(), byte_size, 1, work_buffer, work_buffer_size);
    delete[] work_buffer;

    if (result != nn::image::OK) {
        addr.deleteGPUMemBlock();
        return false;
    }

    if (slot1) {
        auto* texture_data = new (heap, -8) agl::TextureData;
        mTextureData1 = texture_data;
        agl::TextureDataInitializerRAW::initialize(
            texture_data, addr.getVoidAddr(), byte_size,
            agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB, dimension.width, dimension.height,
            nullptr);
        eui::SetupTextureInfoByAglTextureData(&mTextureSlot1, *mTextureData1, nullptr);
        mHasTextureSlot1 = true;
    } else {
        auto* texture_data = new (heap, 8) agl::TextureData;
        mTextureData0 = texture_data;
        agl::TextureDataInitializerRAW::initialize(
            texture_data, addr.getVoidAddr(), byte_size,
            agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB, dimension.width, dimension.height,
            nullptr);
        eui::SetupTextureInfoByAglTextureData(&mTextureSlot0, *mTextureData0, nullptr);
        mHasTextureSlot0 = true;
    }

    return true;
}

void PictureResource::clearTextureRefs() {
    mHasTextureSlot0 = false;
    mHasTextureSlot1 = false;

    if (mTextureData0) {
        mTextureSlot0.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);
        mTextureData0 = nullptr;
    }

    if (mTextureData1) {
        mTextureSlot1.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);
        mTextureData1 = nullptr;
    }
}

}  // namespace uking::ui
