#include "Game/Actor/actNpcShopData.h"

#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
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

}  // namespace uking::act
