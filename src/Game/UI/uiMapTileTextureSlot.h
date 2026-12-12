#pragma once

#include <basis/seadTypes.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiMapArea.h"
#include "Game/UI/uiMapTileTextureHandle.h"
#include "Game/UI/uiMapTileTextureMaterial.h"
#include "Game/UI/uiMapTileTexturePane.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Pane;
}  // namespace nn::ui2d

namespace uking::ui {

class MapTileTextureSlot;

class MapTileTextureSlot {
public:
    /// Information about the tile that should currently be shown.
    class Param {
    public:
        virtual ~Param() = default;

        bool mReloadRequested;  // 0x08
        u8 _09[7];              // 0x09
        void* mTexture;         // 0x10
        s32 mTileLevel;         // 0x18
    };
    KSYS_CHECK_SIZE_NX150(Param, 0x20);

    MapTileTextureSlot() = default;
    virtual ~MapTileTextureSlot();

    void updateMapTile(Param& param);
    void updateMapTileAlpha();
    void updateMapBgTile(Param& param);
    void updateMapTileLoadState(void* texture, s32 index);
    void startMapTileLoad(s32 index);

    s32 mRow = 0;                     // 0x08
    MapTileTextureHandle mHandle;     // 0x10
    u8 mAlphaFull = 0;                // 0x88
    u8 mAlphaFullPrev = 0;            // 0x89
    u8 mAlphaEmpty = 0;               // 0x8a
    u8 mAlphaEmptyPrev = 0;           // 0x8b
    s32 mAlphaState = 0;              // 0x8c
    nn::ui2d::Pane* mPane = nullptr;  // 0x90
    MapArea* mArea = nullptr;         // 0x98
};
KSYS_CHECK_SIZE_NX150(MapTileTextureSlot, 0xa0);

/// Builds the texture path ("%s%s_%c-%c%s.bmaptex") for the given map area and tile level.
void formatMapTileTexturePath(MapArea* area, s32 tile_level, sead::BufferedSafeString* path);

/// The SDK headers do not expose nn::ui2d::Material's texture map; the map tile code
/// replaces its first texture when a texture finishes loading.
inline void*& materialTexture(nn::ui2d::Material* material) {
    return reinterpret_cast<MapTileTextureMaterial*>(material)->mTextureMap->mTexture;
}

/// nn::ui2d::Pane does not provide a getter for its alpha in the SDK headers.
inline u8 getPaneAlpha(const nn::ui2d::Pane* pane) {
    return reinterpret_cast<const MapTileTexturePane*>(pane)->mAlpha;
}

inline void setPaneAlpha(nn::ui2d::Pane* pane, u8 alpha) {
    reinterpret_cast<MapTileTexturePane*>(pane)->mAlpha = alpha;
}

}  // namespace uking::ui
