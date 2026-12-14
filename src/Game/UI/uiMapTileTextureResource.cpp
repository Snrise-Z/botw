#include "Game/UI/uiMapTileTextureResource.h"

#include <common/aglTextureData.h>
#include <g3d/aglNW4FToNN.h>
#include <g3d/aglTextureDataInitializerG3D.h>
#include <math/seadMathCalcCommon.h>
#include <nn/g3d/g3d_ResFile.h>
#include "Game/UI/uiManager.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"

namespace uking::ui {

// NON_MATCHING: the instructions are identical, but the compiler picks a different register for
// one of the vtable pointers that are stored.
MapTileTextureResource::MapTileTextureResource() {}

MapTileTextureResource::~MapTileTextureResource() {}

s32 MapTileTextureResource::getLoadDataAlignment() const {
    return 0x2000;
}

bool MapTileTextureResource::m2_() {
    return mIsLoaded;
}

// NON_MATCHING: the library models agl::TextureData::getMinHeight_ as returning a 16-bit value,
// so the compiler widens its result before taking the maximum and picks an unsigned comparison;
// the original compares the wider value directly and compares it signed. The calls, the values and
// the logic are identical, and the code matches exactly once getMinHeight_ returns s32.
void MapTileTextureResource::doCreate_(u8* buffer, u32, sead::Heap*) {
    mResFile = nn::g3d::ResFile::ResCast(buffer);

    auto* texture_data = Manager::instance()->mMapTileTextureData.getForCurrentCore();
    agl::g3d::TextureDataInitializerG3D::initialize(texture_data, buffer, 0);

    // The texture fields are protected in agl, so view the texture through an accessor.
    auto* texture = static_cast<agl::TextureDataAccessor*>(texture_data);

    const u16 width = sead::Mathu::max(texture->mSurface.mWidth, u32(1));
    const u16 height = sead::Mathi::max(texture->getMinHeight_(), texture->mSurface.mHeight);

    mTextureInfo.mWidth = width;
    mTextureInfo.mHeight = height;

    texture->mTexture.setReference_();
    mTextureInfo.mTexture =
        reinterpret_cast<nn::ui2d::ResourceTextureInfo*>(texture->mImageByteSize);

    mIsLoaded = true;
}

void MapTileTextureResource::onDestroy_() {
    if (!mResFile)
        return;

    mResFile->ReleaseTexture();
    agl::g3d::ResFile::Cleanup(mResFile);
    unrelocateResFile(mResFile);
    mResFile = nullptr;
}

}  // namespace uking::ui