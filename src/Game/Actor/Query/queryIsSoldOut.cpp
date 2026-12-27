#include "Game/Actor/Query/queryIsSoldOut.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorParam.h"

namespace uking::query {

IsSoldOut::IsSoldOut(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsSoldOut::~IsSoldOut() = default;

int IsSoldOut::doQuery() {
    if (mTableName == "Current" || mTableName.isEmpty())
        return ui::isCurrentShopSoldOut();

    if (auto* npc = sead::DynamicCast<act::NPC>(mActor)) {
        auto& shop = npc->getShopData();
        auto* shop_data = mActor->getParam()->getRes().mShopData;
        if (shop.giveItem(shop_data, mActor->getName(), mTableName, false))
            return shop.isAllSoldOut();
    }
    return 0;
}

void IsSoldOut::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "TableName");
}

void IsSoldOut::loadParams() {
    getDynamicParam(&mTableName, "TableName");
}

}  // namespace uking::query
