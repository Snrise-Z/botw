#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

class PouchItem;

/// One entry of the shop's item list: its name, counts, prices, and the item state that the shop
/// UI assigns to it.
class ShopItemInfo {
public:
    ShopItemInfo();

private:
    sead::FixedSafeString<64> mName;  // 0x00
    s32 mCount = 0;                   // 0x58
    s32 mStockType = 0;               // 0x5c
    s32 mPrice = 0;                   // 0x60
    s32 mDisplayType = 0;             // 0x64
    s32 mState = -1;                  // 0x68
    bool mIsAvailable = false;        // 0x6c
    u8 _6d[3];                        // 0x6d
    PouchItem* mPouchItem = nullptr;  // 0x70
};
KSYS_CHECK_SIZE_NX150(ShopItemInfo, 0x78);

}  // namespace uking::ui
