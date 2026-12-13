#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::res {
class Shop;
}

namespace uking::act {

/// @return whether the given shop table can create a make item list, taking porch materials into
/// account as requested.
bool canCreateMakeItemList(ksys::res::Shop* shop, const sead::SafeString& table_name,
                           bool include_porch_main_mat, bool include_porch_sub_mat);

/// @return whether the recipe of the given item requires one of the requested porch materials.
bool hasRecipeMaterialInPorch(const sead::SafeString& item_name, bool include_porch_main_mat,
                              bool include_porch_sub_mat);

/// Holds the item data of a shop NPC (prices and remaining stock).
class NpcShopData {
public:
    struct Item {
        sead::FixedSafeString<32> name;  // 0x00
        s32 price = -1;                  // 0x38
        s32 stock = 0;                   // 0x3c
        s32 num_stock = 0;               // 0x40
        s32 value = 0;                   // 0x44
    };
    KSYS_CHECK_SIZE_NX150(Item, 0x48);

    virtual ~NpcShopData() = default;

    /// Fills the item list from the given shop table, as well as the additional shop tables.
    /// @param key_prefix Prefix used to build the game data flag key of every item.
    /// @param monster_shop Whether the shop is a monster shop (affects the buying price).
    bool giveItem(ksys::res::Shop* shop, const sead::SafeString& key_prefix,
                  const sead::SafeString& table_name, bool monster_shop);

    /// Allocates the item buffer for the given shop, sized so that giveItem() can fill in every
    /// item of the shop's tables.
    bool initFromBshopMaybe(ksys::res::Shop* shop, sead::Heap* heap);

    /// Releases the item buffer and resets the item count.
    void freeItemBuffer();

    /// Loads the item names of the given shop table into the item buffer.
    bool loadMakeItemNamesFromShopTable(ksys::res::Shop* shop, const sead::SafeString& table_name);

    /// Saves the number of sold items of every item to the game data.
    bool saveStockToGameData(const sead::SafeString& key_prefix) const;

    /// @return whether every item of the shop is sold out.
    bool isAllSoldOut() const;

    /// Loads the names of the items whose recipes require one of the requested porch materials.
    bool collectRecipesWithPorchMaterials(ksys::res::Shop* shop, const sead::SafeString& table_name,
                                          bool include_porch_main_mat, bool include_porch_sub_mat);

private:
    /* 0x08 */ sead::Buffer<Item> mItems;
    /* 0x18 */ s32 mNumItems{};
};
KSYS_CHECK_SIZE_NX150(NpcShopData, 0x20);

}  // namespace uking::act
