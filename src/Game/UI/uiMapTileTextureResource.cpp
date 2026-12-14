#include "Game/UI/uiMapTileTextureResource.h"

#include <g3d/aglNW4FToNN.h>
#include <nn/g3d/g3d_ResFile.h>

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

void MapTileTextureResource::onDestroy_() {
    if (!mResFile)
        return;

    mResFile->ReleaseTexture();
    agl::g3d::ResFile::Cleanup(mResFile);
    unrelocateResFile(mResFile);
    mResFile = nullptr;
}

}  // namespace uking::ui