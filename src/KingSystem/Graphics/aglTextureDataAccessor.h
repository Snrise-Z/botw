#pragma once

#include <common/aglTextureData.h>

namespace agl {

/// A view of agl::TextureData that re-exposes the texture fields used by code outside the agl
/// module, e.g. when building an nn::ui2d::TextureInfo from a texture. agl keeps those fields
/// protected, so a deriving class is used to make them accessible without duplicating the layout.
struct TextureDataAccessor : TextureData {
    using TextureData::mDebugLabel;
    using TextureData::mImageAddr;
    using TextureData::mImageByteSize;
    using TextureData::mMipAddr;
    using TextureData::mSurface;
    using TextureData::mTexture;
    using TextureData::mTextureFormat;
};

}  // namespace agl
