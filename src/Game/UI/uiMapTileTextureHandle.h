#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Material;
}

namespace uking::ui {

/// A map tile texture resource handle. The map tile code stores here the resource
/// handle, the material whose texture is replaced and the path of the loaded file.
class MapTileTextureHandle {
public:
    MapTileTextureHandle() = default;
    virtual ~MapTileTextureHandle();

    void applyLoadedMapTileTexture();

    ksys::res::Handle* mResHandle = nullptr;  // 0x08
    nn::ui2d::Material* mMaterial = nullptr;  // 0x10
    s32 mLoadState = 0;                       // 0x18
    s8 mAppliedIndex = -1;                    // 0x1c
    sead::FixedSafeString<64> mPath;          // 0x20
};
KSYS_CHECK_SIZE_NX150(MapTileTextureHandle, 0x78);

/// Requests the given map tile texture for the handle.
void requestLoadMapTileTexture(MapTileTextureHandle* handle, void* texture, sead::SafeString* path);

}  // namespace uking::ui
