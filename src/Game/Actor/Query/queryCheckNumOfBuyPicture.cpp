#include "Game/Actor/Query/queryCheckNumOfBuyPicture.h"
#include <evfl/Query.h>
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::query {

CheckNumOfBuyPicture::CheckNumOfBuyPicture(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckNumOfBuyPicture::~CheckNumOfBuyPicture() = default;

int CheckNumOfBuyPicture::doQuery() {
    const s32 trade_item_num = ksys::gdt::getFlag_Shop_TradeItemNum(false);

    const char* item_name;
    ksys::gdt::getFlag_Shop_SelectItemName(&item_name, false);

    s32 available = 0;
    if (auto* gdm = ksys::gdt::Manager::instance()) {
        const int category = ui::getPictureBookCategoryFromPhotoName(item_name);
        auto* trigger_param = gdm->getParam().get().getBuffer();
        available = trigger_param->getNumSetBoolFlagsPerCategory(category) -
                    trigger_param->getNumLoadedBoolFlagsPerCategory(category) -
                    ui::countUnregisteredPictureBookEntries(category);
    }

    return trade_item_num <= available;
}

void CheckNumOfBuyPicture::loadParams(const evfl::QueryArg& arg) {}

void CheckNumOfBuyPicture::loadParams() {}

}  // namespace uking::query
