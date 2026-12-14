#include "Game/UI/uiPictureResource.h"

#include <common/aglTextureData.h>
#include "KingSystem/Graphics/aglGPUMemAddrBase.h"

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
