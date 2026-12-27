#include "Game/Actor/Query/queryCheckSiteBossDamageAnm.h"
#include <evfl/Query.h>
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::query {

CheckSiteBossDamageAnm::CheckSiteBossDamageAnm(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckSiteBossDamageAnm::~CheckSiteBossDamageAnm() = default;

int CheckSiteBossDamageAnm::doQuery() {
    auto* boss = sead::DynamicCast<act::SiteBoss>(mActor);
    if (!boss || boss->mFlags.isOffBit(11))
        return 0;

    auto* as_list = boss->getASList();
    if (!as_list)
        return 0;

    if (as_list->getCurrentASName(0, 0).findIndex("Wait") != -1)
        return 1;
    if (as_list->getCurrentASName(0, 0) == "BigDamage_Demo")
        return as_list->getSequenceValue(0, 0, ksys::as::getSlotFrame, 0) > 20.0f;
    return 0;
}

void CheckSiteBossDamageAnm::loadParams(const evfl::QueryArg& arg) {}

void CheckSiteBossDamageAnm::loadParams() {}

}  // namespace uking::query
