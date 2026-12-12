#include "Game/Actor/Query/queryCheckWeaponVacancyItem.h"
#include <evfl/Query.h>
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::query {

CheckWeaponVacancyItem::CheckWeaponVacancyItem(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckWeaponVacancyItem::~CheckWeaponVacancyItem() = default;

int CheckWeaponVacancyItem::doQuery() {
    return ksys::act::callCheckWeaponFreeSlotHandler("Weapon_Sword_001", *mCount);
}

void CheckWeaponVacancyItem::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "Count");
}

void CheckWeaponVacancyItem::loadParams() {
    getDynamicParam(&mCount, "Count");
}

}  // namespace uking::query
