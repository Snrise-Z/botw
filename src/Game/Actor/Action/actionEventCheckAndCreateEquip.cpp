#include "Game/Actor/Action/actionEventCheckAndCreateEquip.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

EventCheckAndCreateEquip::EventCheckAndCreateEquip(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventCheckAndCreateEquip::~EventCheckAndCreateEquip() = default;

bool EventCheckAndCreateEquip::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: identical logic; getEquipTypeFromProfile is an out-of-line helper whose first
// parameter is unused in the original, so the original call site does not set that argument
// register. clang also reorders the equipment-type check and the getAddLife call. Codegen only.
void EventCheckAndCreateEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    const char* profile = nullptr;
    auto* info_data = ksys::act::InfoData::instance();
    info_data->getActorProfile(&profile, mTargetActorName_d.cstr());

    s32 equip_type = 3;
    if (profile)
        equip_type = getEquipTypeFromProfile(info_data, sead::SafeString(profile));

    if (equip_type == 3) {
        sead::FixedSafeString<64> same_group_name;
        if (ksys::act::getSameGroupActorName(&same_group_name, mTargetActorName_d)) {
            profile = nullptr;
            info_data->getActorProfile(&profile, same_group_name.cstr());
            equip_type =
                profile ? getEquipTypeFromProfile(info_data, sead::SafeString(profile)) : 3;
        } else {
            equip_type = 3;
        }
    }

    uking::act::WeaponModifierInfo modifier;
    modifier.set(*mSharpWeaponAddType_d, *mSharpWeaponAddValue_d);

    const s32 life =
        uking::ui::getItemGeneralLife(mTargetActorName_d.cstr()) + modifier.getAddLife();

    auto* create_mgr = uking::act::CreatePlayerEquipActorMgr::instance();
    if (!create_mgr || equip_type == 3) {
        setFailed();
        return;
    }

    auto* player = uking::act::PlayerInfo::instance()->getPlayer();
    if (!player) {
        setFailed();
        setFinished();
        return;
    }

    switch (equip_type) {
    case 0:
        if (player->isWeaponEquipped()) {
            setFinished();
            return;
        }
        break;
    case 1:
        if (player->isShieldEquipped()) {
            setFinished();
            return;
        }
        break;
    case 2:
        if (player->isBowEquipped()) {
            setFinished();
            return;
        }
        break;
    default:
        setFinished();
        return;
    }

    uking::ui::PauseMenuDataMgr::instance()->autoEquipLastAddedItem();
    create_mgr->requestCreateWeapon(mTargetActorName_d, life, &modifier,
                                    sead::SafeString::cEmptyString);

    player = uking::act::PlayerInfo::instance()->getPlayer();
    if (!player)
        return;

    if (equip_type == 2) {
        sendMessageMaybe(*player->getMesTransceiverId(), ksys::MessageType(0x13080002), nullptr);
    } else if (equip_type == 1) {
        sendMessageMaybe(*player->getMesTransceiverId(), ksys::MessageType(0x13080001), nullptr);
    } else if (equip_type == 0) {
        sendMessageMaybe(*player->getMesTransceiverId(), ksys::MessageType(0x13080000), nullptr);
    }
}

void EventCheckAndCreateEquip::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventCheckAndCreateEquip::loadParams_() {
    getDynamicParam(&mSharpWeaponAddValue_d, "SharpWeaponAddValue");
    getDynamicParam(&mSharpWeaponAddType_d, "SharpWeaponAddType");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

void EventCheckAndCreateEquip::calc_() {
    auto* mgr = uking::act::CreatePlayerEquipActorMgr::instance();
    if (!mgr || !mgr->areAllWeaponActorsReady())
        return;

    setFinished();
}

}  // namespace uking::action
