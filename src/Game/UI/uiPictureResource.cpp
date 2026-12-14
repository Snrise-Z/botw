#include "Game/UI/uiPictureResource.h"

#include <basis/seadNew.h>
#include <common/aglTextureData.h>
#include <common/aglTextureEnum.h>
#include <heap/seadHeap.h>
#include <new>
#include <nn/image.h>

#include "KingSystem/Graphics/aglTextureDataInitializerRAW.h"
#include "KingSystem/Graphics/aglTextureTileConverter.h"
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

    const agl::GPUMemAddrBase addr(
        reinterpret_cast<TextureDataImageAddrView*>(mTextureData0)->mImageAddr, 0);
    addr.deleteGPUMemBlock();

    delete mTextureData0;
    mTextureData0 = nullptr;
}

void PictureResource::releaseTextureSlot1() {
    mHasTextureSlot1 = false;

    if (!mTextureData1)
        return;

    mTextureSlot1.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);

    const agl::GPUMemAddrBase addr(
        reinterpret_cast<TextureDataImageAddrView*>(mTextureData1)->mImageAddr, 0);
    addr.deleteGPUMemBlock();

    delete mTextureData1;
    mTextureData1 = nullptr;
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

// NON_MATCHING: the original zero-initialises the GPUMemAddrBase on the allocation-failure path
// before returning; the compiler here elides those dead stores. It also copies the argument for
// TextureDataInitializerRAW with paired loads instead of field by field, and the remaining
// differences are register allocation and instruction scheduling only. The same values are read
// and the same calls are made.
bool PictureResource::decodeJpegIntoSlot(s32 decode_param, bool slot1) {
    if (slot1)
        releaseTextureSlot1();
    else
        releaseTextureSlot0();

    nn::image::JpegDecoder decoder;
    decoder.SetImageData(getRawData(), getRawSize());
    if (!slot1)
        decoder.SetResolutionDenominator(decode_param);

    if (decoder.Analyze() != nn::image::JpegStatus::OK)
        return false;

    const s64 work_buffer_size = decoder.GetAnalyzedWorkBufferSize();
    const nn::image::Dimension dimension = decoder.GetAnalyzedDimension();
    const s32 width = static_cast<s32>(dimension.width);
    const s32 height = static_cast<s32>(dimension.height);

    const u32 byte_size = agl::TextureTileConverter::calcByteSize(
        agl::TextureType::cTextureType_2D, agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB,
        width, height, 1, 1, agl::TextureTileConverter::Mode::cMode_2);

    sead::Heap* heap = ksys::OverlayArenaSystem::instance()->getJpegHeap();
    if (!heap || heap->getMaxAllocatableSize(8) < static_cast<size_t>(work_buffer_size))
        return false;

    u8* work_buffer = new (heap, 0x10, std::nothrow) u8[work_buffer_size];
    if (!work_buffer)
        return false;

    const s32 alignment = slot1 ? -0x2000 : 0x2000;

    heap = ksys::OverlayArenaSystem::instance()->getJpegHeap();
    if (!heap || heap->getMaxAllocatableSize(8) < byte_size) {
        delete[] work_buffer;
        return false;
    }

    auto* block = new (heap, 8) agl::GPUMemBlock<u8>;
    if (!block->tryAllocBuffer_(byte_size, heap, alignment, agl::MemoryAttribute::CpuCached)) {
        delete[] work_buffer;
        return false;
    }
    agl::GPUMemAddrBase addr(*block, 0);

    if (!addr.isValid()) {
        delete[] work_buffer;
        return false;
    }

    void* image = addr.getAlignmentAddress();
    const auto decode_result = decoder.Decode(image, byte_size, 1, work_buffer, work_buffer_size);
    delete[] work_buffer;

    if (decode_result != nn::image::JpegStatus::OK) {
        addr.deleteGPUMemBlock();
        return false;
    }

    if (slot1) {
        auto* texture_data = new (heap, -8) agl::TextureData();
        mTextureData1 = texture_data;
        agl::TextureDataInitializerRAW::initialize(
            texture_data, reinterpret_cast<const agl::GPUMemVoidAddr&>(addr), byte_size,
            agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB, width, height, nullptr);
        eui::SetupTextureInfoByAglTextureData(&mTextureSlot1, *texture_data, nullptr);
        mHasTextureSlot1 = true;
    } else {
        auto* texture_data = new (heap, 8) agl::TextureData();
        mTextureData0 = texture_data;
        agl::TextureDataInitializerRAW::initialize(
            texture_data, reinterpret_cast<const agl::GPUMemVoidAddr&>(addr), byte_size,
            agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB, width, height, nullptr);
        eui::SetupTextureInfoByAglTextureData(&mTextureSlot0, *texture_data, nullptr);
        mHasTextureSlot0 = true;
    }

    return true;
}

}  // namespace uking::ui
