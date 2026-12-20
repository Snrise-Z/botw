#include "Game/UI/uiJpegTextureResource.h"

#include <basis/seadNew.h>
#include <common/aglGPUMemAddr.h>
#include <common/aglGPUMemBlock.h>
#include <common/aglTextureData.h>
#include <utility/aglTextureDataInitializerRAW.h>
#include <utility/aglTextureTileConverter.h>

// nnsdk ships an older nn/image.h that shadows the NintendoSDK one on the include path, so pull
// the NintendoSDK header in by path. It declares the full 0x50-byte JpegDecoder layout.
#include "../../../lib/NintendoSDK/include/nn/image.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Resource/resJpegTextureLoadArg.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/System/OverlayArenaSystem.h"
#include "KingSystem/System/UI/euiDynamicCapturePane.h"

namespace uking::ui {

namespace {

/// Set while a JPEG decode is in progress; cleared once the texture has been created. It is kept
/// even though this translation unit never reads it because the reader is not decompiled yet.
__attribute__((used)) bool sIsDecodingJpeg = false;

/// Frees the texture data bound to @a info and invalidates the texture reference.
void releaseTextureSlot(nn::ui2d::TextureInfo& info, agl::TextureData*& texture_data) {
    if (!texture_data)
        return;

    info.mTexture = reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(-1);

    // The texture's image address is protected in agl, so view the fields through an accessor. Its
    // GPUMemVoidAddr is laid out like the GPUMemAddrBase that owns (and can free) the block.
    auto* texture = static_cast<agl::TextureDataAccessor*>(texture_data);
    const agl::GPUMemAddrBase addr(
        reinterpret_cast<const agl::GPUMemAddrBase&>(texture->mImageAddr), 0);
    addr.deleteGPUMemBlock();

    delete texture_data;
    texture_data = nullptr;
}

}  // namespace

JpegTextureResource::JpegTextureResource() = default;

JpegTextureResource::~JpegTextureResource() {
    mIsLoaded = false;
    releaseTextureSlot(mTextureInfo0, mTextureData0);
    releaseTextureSlot(mTextureInfo1, mTextureData1);
}

void JpegTextureResource::onDestroy_() {
    mIsLoaded = false;
    releaseTextureSlot(mTextureInfo0, mTextureData0);
    releaseTextureSlot(mTextureInfo1, mTextureData1);
}

bool JpegTextureResource::m2_() {
    return mIsLoaded;
}

// NON_MATCHING: the compiler keeps a slightly different stack frame, hoists the vtable load out of
// the branch and does not reload the receiver before the second load-argument query; the type
// check, the denominator and the fallback value are identical.
s32 JpegTextureResource::getResolutionDenominator() const {
    if (!ksys::res::getResLoadArgAllocSize())
        return 8;

    const auto* arg =
        static_cast<ksys::res::JpegTextureLoadArg*>(ksys::res::getResLoadArgAllocSize());
    if (!arg || !arg->checkDerivedRuntimeTypeInfo(
                    ksys::res::JpegTextureLoadArg::getRuntimeTypeInfoStatic()))
        return 8;

    return arg->mResolutionDenominator;
}

// NON_MATCHING: register allocation and instruction scheduling differ and one address is computed
// earlier than in the original; every call and its arguments are identical.
void JpegTextureResource::doCreate_(u8* buffer, u32 buffer_size, sead::Heap*) {
    if (!buffer) {
        mIsLoaded = false;
        return;
    }

    sIsDecodingJpeg = true;
    mIsLoaded = false;
    releaseTextureSlot(mTextureInfo0, mTextureData0);

    sead::Heap* heap = getHeap();
    const s32 denominator = getResolutionDenominator();

    nn::image::JpegDecoder decoder;
    decoder.SetImageData(buffer, buffer_size);
    decoder.SetResolutionDenominator(denominator);

    if (decoder.Analyze() != nn::image::OK)
        return;

    const s64 work_buffer_size = decoder.GetAnalyzedWorkBufferSize();
    const nn::image::Dimension dimension = decoder.GetAnalyzedDimension();
    const u32 byte_size = agl::TextureTileConverter::calcByteSize(
        agl::TextureType::cTextureType_2D, agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB,
        dimension.width, dimension.height, 1, 1, agl::TextureTileConverter::cMode_Tiled);

    u8* work_buffer = sead::AllocBuffer(work_buffer_size, heap, 0x10);

    sead::Heap* jpeg_heap = ksys::OverlayArenaSystem::instance()->getJpegHeap();
    auto* memory_block = new (jpeg_heap, 8) agl::GPUMemBlock<u8>;
    memory_block->allocBuffer_(byte_size, jpeg_heap, 0x2000, agl::MemoryAttribute::CpuCached);

    agl::GPUMemAddrBase addr(*memory_block, 0);
    const nn::image::JpegStatus result =
        decoder.Decode(addr.getAlignmentAddress(), byte_size, 1, work_buffer, work_buffer_size);
    if (work_buffer)
        delete[] work_buffer;

    if (result != nn::image::OK) {
        addr.deleteGPUMemBlock();
        return;
    }

    auto* texture_data = new (heap, 8) agl::TextureData;
    mTextureData0 = texture_data;
    agl::TextureDataInitializerRAW::initialize(texture_data, addr.getVoidAddr(), byte_size,
                                               agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB,
                                               dimension.width, dimension.height, nullptr);
    eui::SetupTextureInfoByAglTextureData(&mTextureInfo0, *mTextureData0, nullptr);

    mIsLoaded = true;
    sIsDecodingJpeg = false;
}

}  // namespace uking::ui
