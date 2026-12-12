#include "Game/Actor/Query/queryCheckCookResultStatus.h"
#include <evfl/Query.h>
#include "Game/Cooking/cookManager.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::query {

CheckCookResultStatus::CheckCookResultStatus(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckCookResultStatus::~CheckCookResultStatus() = default;

int CheckCookResultStatus::doQuery() {
    auto* mgr = CookingMgr::instance();
    if (!mgr)
        return 0;

    CookItem item;
    mgr->getCookItem(item);

    switch (*mCheckType) {
    case 0:
        return !ksys::act::hasTag(item.actor_name, 0x79d08644);
    case 1:
        return item.is_crit;
    default:
        return 0;
    }
}

void CheckCookResultStatus::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckType");
}

void CheckCookResultStatus::loadParams() {
    getDynamicParam(&mCheckType, "CheckType");
    getAITreeVariable(&mCurrentCookResultHolder, "CurrentCookResultHolder");
}

}  // namespace uking::query
