#include "Game/Actor/Query/queryIsNoEquipArmorAnyTarget.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

IsNoEquipArmorAnyTarget::IsNoEquipArmorAnyTarget(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsNoEquipArmorAnyTarget::~IsNoEquipArmorAnyTarget() = default;

int IsNoEquipArmorAnyTarget::doQuery() {
    bool any_armor_slot_empty;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        any_armor_slot_empty = act::PlayerBase::isAnyArmorSlotEmpty(accessor);
    }
    return any_armor_slot_empty;
}

void IsNoEquipArmorAnyTarget::loadParams(const evfl::QueryArg& arg) {}

void IsNoEquipArmorAnyTarget::loadParams() {}

}  // namespace uking::query
