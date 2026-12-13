#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class Shop;
}

namespace uking::act {

/// @return whether the given shop table can create a make item list, taking porch materials into
/// account as requested.
bool canCreateMakeItemList(ksys::res::Shop* shop, const sead::SafeString& table_name,
                           bool include_porch_main_mat, bool include_porch_sub_mat);

/// Holds the item data of a shop NPC (prices and remaining stock).
class NpcShopData {
public:
    struct Item {
        sead::FixedSafeString<32> name;  // 0x00
        s32 price;                       // 0x38
        s32 stock;                       // 0x3c
        s32 num_stock;                   // 0x40
        s32 value;                       // 0x44
    };
    KSYS_CHECK_SIZE_NX150(Item, 0x48);

    /// Fills the item list from the given shop table, as well as the additional shop tables.
    /// @param key_prefix Prefix used to build the game data flag key of every item.
    /// @param monster_shop Whether the shop is a monster shop (affects the buying price).
    bool giveItem(ksys::res::Shop* shop, const sead::SafeString& key_prefix,
                  const sead::SafeString& table_name, bool monster_shop);

private:
    /* 0x00 */ u8 _0[8];
    /* 0x08 */ sead::Buffer<Item> mItems;
    /* 0x18 */ s32 mNumItems;
};

}  // namespace uking::act
