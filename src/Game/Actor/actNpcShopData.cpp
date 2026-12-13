#include "Game/Actor/actNpcShopData.h"

#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Resource/Actor/resResourceShop.h"

namespace uking::act {

namespace {

// Tables that are added to every shop in addition to the shop's own table.
const sead::FixedSafeString<32> sUpdateAdditionalShopTable("Update_Additional_Shop");
const sead::FixedSafeString<32> sAocAdditionalShopTable("AoC_Additional_Shop");

KSYS_ALWAYS_INLINE bool addItemsFromTable(sead::Buffer<NpcShopData::Item>& items, s32& num_items,
                                          ksys::res::Shop* shop, const sead::SafeString& table_name,
                                          const sead::SafeString& key_prefix, bool monster_shop,
                                          bool check_stock, ksys::act::InfoData* info_data,
                                          ksys::gdt::Manager* gdt_manager) {
    const s32 table_idx = shop->findTableIndex(table_name);
    if (table_idx == -1)
        return false;

    const auto& table = shop->getTables()[table_idx];
    const s32 num = table.items.size();
    if (num < 1)
        return false;

    for (s32 i = 0; i < num; ++i) {
        const auto& shop_item = table.items[i];
        if (shop_item.demo_flag.ref() &&
            !ksys::gdt::isGetSameGroupActorName2(shop_item.name.ref(), false))
            continue;

        items[num_items].name = shop_item.name.ref();

        if (monster_shop)
            items[num_items].price =
                ksys::act::getMonsterShopBuyMamo(info_data, items[num_items].name.cstr());
        else
            items[num_items].price =
                ksys::act::getItemBuyingPrice(info_data, items[num_items].name.cstr());
        items[num_items].price += shop_item.price_adjustment.ref();
        items[num_items].num_stock = shop_item.num_stock.ref();
        items[num_items].value = shop_item.price.ref();

        sead::FixedSafeString<128> base;
        base = key_prefix;
        base.append('_');
        sead::FixedSafeString<128> key;
        key = base;
        key.append(items[num_items].name);

        s32 stock = 0;
        if (check_stock) {
            if (gdt_manager->getParam().get().getS32(&stock, key))
                items[num_items].stock = items[num_items].num_stock - stock;
        } else {
            gdt_manager->getParam().get().getS32(&stock, key);
            items[num_items].stock = items[num_items].num_stock - stock;
        }

        ++num_items;
    }

    return true;
}

}  // namespace

// NON_MATCHING: only register allocation, instruction scheduling and the dispatch of the string
// termination helper differ. The control flow, field layout and memory accesses are identical.
bool NpcShopData::giveItem(ksys::res::Shop* shop, const sead::SafeString& key_prefix,
                           const sead::SafeString& table_name, bool monster_shop) {
    if (!shop)
        return false;

    auto* info_data = ksys::act::InfoData::instance();
    auto* gdt_manager = ksys::gdt::Manager::instance();
    if (!info_data || !gdt_manager)
        return false;

    s32 num_items = 0;

    if (!addItemsFromTable(mItems, num_items, shop, table_name, key_prefix, monster_shop, false,
                           info_data, gdt_manager))
        return false;

    addItemsFromTable(mItems, num_items, shop, sUpdateAdditionalShopTable, key_prefix, monster_shop,
                      true, info_data, gdt_manager);

    auto* aoc_manager = ksys::aoc::Manager::instance();
    if (aoc_manager && aoc_manager->getVersion() != 0)
        addItemsFromTable(mItems, num_items, shop, sAocAdditionalShopTable, key_prefix,
                          monster_shop, true, info_data, gdt_manager);

    mNumItems = num_items;
    return true;
}

bool NpcShopData::initFromBshopMaybe(ksys::res::Shop* shop, sead::Heap* heap) {
    if (!shop || !heap)
        return false;

    s32 num_items = 0;

    const s32 num_tables = shop->getTableNum();
    for (s32 i = 0; i < num_tables; ++i) {
        const auto& table = shop->getTables()[i];
        if (table.column_num.ref() > num_items)
            num_items = table.column_num.ref();
    }

    const s32 update_idx = shop->findTableIndex(sUpdateAdditionalShopTable);
    if (update_idx != -1) {
        const auto& table = shop->getTables()[update_idx];
        if (table.items.size() > 0)
            num_items += table.column_num.ref();
    }

    auto* aoc_manager = ksys::aoc::Manager::instance();
    if (aoc_manager && aoc_manager->getVersion() != 0) {
        const s32 aoc_idx = shop->findTableIndex(sAocAdditionalShopTable);
        if (aoc_idx != -1) {
            const auto& table = shop->getTables()[aoc_idx];
            if (table.items.size() > 0)
                num_items += table.column_num.ref();
        }
    }

    if (num_items < 1)
        return false;

    mItems.allocBufferAssert(num_items, heap);
    return true;
}

void NpcShopData::freeItemBuffer() {
    mItems.freeBuffer();
    mNumItems = 0;
}

bool NpcShopData::loadMakeItemNamesFromShopTable(ksys::res::Shop* shop,
                                                 const sead::SafeString& table_name) {
    if (!shop || !ksys::act::InfoData::instance())
        return false;

    const s32 idx = shop->findTableIndex(table_name);
    if (idx == -1)
        return false;

    const auto& table = shop->getTables()[idx];
    const s32 num = table.items.size();
    if (num == 0)
        return false;

    for (s32 i = 0; i < num; ++i)
        mItems[i].name = table.items[i].name.ref();

    mNumItems = num;
    return true;
}

bool NpcShopData::saveStockToGameData(const sead::SafeString& key_prefix) const {
    auto* gdt_manager = ksys::gdt::Manager::instance();

    sead::FixedSafeString<128> base;
    base = key_prefix;
    base.append('_');

    if (mItems.size() == 0)
        return true;

    for (s32 i = 0; i < mItems.size(); ++i) {
        sead::FixedSafeString<128> key;
        key = base;
        key.append(mItems[i].name);

        if (!gdt_manager->setS32(mItems[i].num_stock - mItems[i].stock, key))
            return false;
    }

    return true;
}

bool NpcShopData::isAllSoldOut() const {
    for (s32 i = 0; i < mNumItems; ++i) {
        if (mItems[i].stock >= 1)
            return false;
    }

    return true;
}

bool NpcShopData::collectRecipesWithPorchMaterials(ksys::res::Shop* shop,
                                                   const sead::SafeString& table_name,
                                                   bool include_porch_main_mat,
                                                   bool include_porch_sub_mat) {
    if (!shop || !ksys::act::InfoData::instance() || !uking::ui::PauseMenuDataMgr::instance())
        return false;

    const s32 idx = shop->findTableIndex(table_name);
    if (idx == -1)
        return false;

    const auto& table = shop->getTables()[idx];
    const s32 num = table.items.size();
    if (num == 0)
        return false;

    s32 count = 0;
    for (s32 i = 0; i < num; ++i) {
        const auto& item = table.items[i];
        if (!hasRecipeMaterialInPorch(item.name.ref(), include_porch_main_mat,
                                      include_porch_sub_mat))
            continue;

        mItems[count].name = item.name.ref();
        ++count;
    }

    mNumItems = count;
    return true;
}

}  // namespace uking::act
