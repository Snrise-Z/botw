#include "Game/Actor/Damage/actPlayerDamageStatus.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::act {

void PlayerDamageStatus::endStatus(s32 status) {
    switch (status) {
    case Heat:
        mStatusFlags.resetBit(Heat);
        break;
    case Cold:
        mStatusFlags.resetBit(Cold);
        break;
    case Shock:
        mStatusFlags.resetBit(Shock);
        break;
    default:
        CommonDamageStatus::endStatus(status);
        break;
    }
}

bool PlayerDamageStatus::hasTemperatureStatusMaybe() const {
    return mStatusFlags.isOn((1 << Heat) | (1 << Cold));
}

bool PlayerDamageStatus::isOwnerInAir() const {
    auto* player = sead::DynamicCast<PlayerBase>(mOwner);
    return player && player->isInAir();
}

bool PlayerDamageStatus::hasLeftEnvironmentStatusSource() const {
    if (CommonDamageStatus::hasLeftEnvironmentStatusSource())
        return true;

    auto* player = sead::DynamicCast<PlayerBase>(mOwner);
    if (!player)
        return false;
    if (player->getAiInhibitor())
        return true;
    if (const auto* object = player->getMapObject();
        object && object->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))
        return true;
    return false;
}

}  // namespace uking::act
