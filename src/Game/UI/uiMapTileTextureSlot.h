#pragma once

#include <basis/seadTypes.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiMapTileTextureHandle.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Pane;
}  // namespace nn::ui2d

namespace uking::ui {

class MapTileTextureSlot;

/// Per-area information used to build map tile texture paths and to decide whether a
/// map tile should be loaded.
class MapArea {
public:
    virtual ~MapArea() = default;

    char mAreaLetter;         // 0x08
    char mAreaDigit;          // 0x09
    u16 mTowerMask;           // 0x0a
    u8 _0c;                   // 0x0c
    bool mIsUnlocked;         // 0x0d
    u16 mOwnedTowerMask;      // 0x0e
    f32 mMinX;                // 0x10
    f32 mMinY;                // 0x14
    f32 mMaxX;                // 0x18
    f32 mMaxY;                // 0x1c
    u8 mTileVisible;          // 0x20
    u8 mTileVisiblePrev;      // 0x21
    bool mShouldRequestLoad;  // 0x22
    u8 _23[5];                // 0x23
};
KSYS_CHECK_SIZE_NX150(MapArea, 0x28);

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

/// The SDK headers do not expose the texture map of nn::ui2d::Material. Model the part
/// of the material that the map tile code replaces when a texture finishes loading.
struct MaterialTextureMap {
    u8 _0[8];
    void* mTexture;  // 0x08
};
KSYS_CHECK_SIZE_NX150(MaterialTextureMap, 0x10);

inline void*& materialTexture(nn::ui2d::Material* material) {
    auto* map = *reinterpret_cast<MaterialTextureMap**>(reinterpret_cast<u8*>(material) + 0x18);
    return map->mTexture;
}

/// nn::ui2d::Pane does not provide a getter for its alpha in the SDK headers.
inline u8 getPaneAlpha(const nn::ui2d::Pane* pane) {
    return *reinterpret_cast<const u8*>(reinterpret_cast<const u8*>(pane) + 0x59);
}

inline void setPaneAlpha(nn::ui2d::Pane* pane, u8 alpha) {
    *reinterpret_cast<u8*>(reinterpret_cast<u8*>(pane) + 0x59) = alpha;
}

}  // namespace uking::ui
