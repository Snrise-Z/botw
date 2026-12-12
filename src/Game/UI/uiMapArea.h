#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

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

}  // namespace uking::ui
