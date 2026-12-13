#include "Game/Actor/Query/queryIsEquipedDyedArmor.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::query {

IsEquipedDyedArmor::IsEquipedDyedArmor(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsEquipedDyedArmor::~IsEquipedDyedArmor() = default;

int IsEquipedDyedArmor::doQuery() {
    bool is_dyed;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        is_dyed = act::PlayerBase::isEquipedDyedArmor(accessor);
    }
    return is_dyed;
}

void IsEquipedDyedArmor::loadParams(const evfl::QueryArg& arg) {}

void IsEquipedDyedArmor::loadParams() {}

}  // namespace uking::query
