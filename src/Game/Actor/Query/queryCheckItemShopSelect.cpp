#include "Game/Actor/Query/queryCheckItemShopSelect.h"
#include <evfl/Query.h>
#include "KingSystem/GameData/gdtManager.h"

namespace uking::query {

CheckItemShopSelect::CheckItemShopSelect(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckItemShopSelect::~CheckItemShopSelect() = default;

int CheckItemShopSelect::doQuery() {
    auto* gdm = ksys::gdt::Manager::instance();
    if (gdm != nullptr) {
        s32 screen_type = -1;
        if (gdm->getParam().get().getS32(&screen_type, "Shop_ScreenType")) {
            int result;
            switch (screen_type) {
            case 0:
                result = 2;
                break;
            case 1:
                result = 0;
                break;
            case 2:
                result = 1;
                break;
            default:
                result = 2;
                break;
            }
            return result;
        }
    }
    return 2;
}

void CheckItemShopSelect::loadParams(const evfl::QueryArg& arg) {}

void CheckItemShopSelect::loadParams() {}

}  // namespace uking::query
