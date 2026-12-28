#include "Game/Actor/Player/Action/actionPlayerRequestRecreateDyeArmor.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/actPlayerCreateMgr.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::action {

PlayerRequestRecreateDyeArmor::PlayerRequestRecreateDyeArmor(const InitArg& arg)
    : PlayerAction(arg) {}

PlayerRequestRecreateDyeArmor::~PlayerRequestRecreateDyeArmor() = default;

bool PlayerRequestRecreateDyeArmor::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

void PlayerRequestRecreateDyeArmor::loadParams_() {}

bool PlayerRequestRecreateDyeArmor::oneShot_() {
    auto* mgr = act::CreatePlayerEquipActorMgr::instance();
    if (!mgr)
        return false;

    auto* player = getPlayer();
    if (!player)
        return false;

    sead::FixedSafeString<64> name;
    for (s32 slot = 0; slot < 3; ++slot) {
        player->getArmorNameOrDefault(slot, &name);
        if (!ksys::act::InfoData::instance()->hasTag(name.cstr(), ksys::act::tags::ArmorDye))
            continue;

        const auto color = player->getArmorDyeColorMaybe(slot);
        mgr->requestCreateArmor(name, s32(color), sead::SafeString::cEmptyString);
    }
    return true;
}

}  // namespace uking::action
