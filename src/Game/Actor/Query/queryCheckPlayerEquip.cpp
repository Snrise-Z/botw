#include "Game/Actor/Query/queryCheckPlayerEquip.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::query {

CheckPlayerEquip::CheckPlayerEquip(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPlayerEquip::~CheckPlayerEquip() = default;

int CheckPlayerEquip::doQuery() {
    auto* player = act::PlayerInfo::instance()->getPlayer();
    if (!player)
        return 0;

    switch (*mPlayerEquipType) {
    case 0:
        return player->isWeaponEquipped();
    case 1:
        return player->isShieldEquipped();
    case 2:
        return player->isBowEquipped();
    default:
        return 0;
    }
}

void CheckPlayerEquip::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "PlayerEquipType");
}

void CheckPlayerEquip::loadParams() {
    getDynamicParam(&mPlayerEquipType, "PlayerEquipType");
}

}  // namespace uking::query
