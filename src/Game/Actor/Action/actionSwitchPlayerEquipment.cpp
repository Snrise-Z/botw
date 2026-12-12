#include "Game/Actor/Action/actionSwitchPlayerEquipment.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiPauseMenuDataMgr.h"

namespace uking::action {

namespace {
constexpr const char* Caller = "action::SwitchPlayerEquipment";
}

SwitchPlayerEquipment::SwitchPlayerEquipment(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SwitchPlayerEquipment::~SwitchPlayerEquipment() = default;

bool SwitchPlayerEquipment::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the per-slot switch flags are materialised with csel (if-conversion) instead of
// branches, so the shared success/join blocks and the cold "head B" block are laid out differently.
// The logic and the instruction count are unchanged.
void SwitchPlayerEquipment::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsFirstCalc = true;
    mHasSetPlayerFlag = false;

    u32 switched = 0;

    if (!mPorchItemName_Weapon_d.isEmpty() && !*mUnequipWeapon_d) {
        if (switchEquipmentByName(mPorchItemName_Weapon_d))
            switched = 2;
    } else if (*mUnequipWeapon_d) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
                data_mgr->unequipAll(ui::PouchItemType::Sword);
                player->switchEquipment(
                    data_mgr->getDefaultEquipment(ui::EquipmentSlot::WeaponRight), 30);
                switched = 2;
            }
        }
    }

    if (!mPorchItemName_Shield_d.isEmpty() && !*mUnequipShield_d) {
        if (switchEquipmentByName(mPorchItemName_Shield_d))
            switched |= 4;
    } else if (*mUnequipShield_d) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
                data_mgr->unequipAll(ui::PouchItemType::Shield);
                player->switchEquipment(
                    data_mgr->getDefaultEquipment(ui::EquipmentSlot::WeaponLeft), 30);
                switched |= 4;
            }
        }
    }

    if (!mPorchItemName_Bow_d.isEmpty() && !*mUnequipBow_d) {
        if (switchEquipmentByName(mPorchItemName_Bow_d))
            switched |= 8;
    } else if (*mUnequipBow_d) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
                data_mgr->unequipAll(ui::PouchItemType::Bow);
                player->switchEquipment(data_mgr->getDefaultEquipment(ui::EquipmentSlot::WeaponBow),
                                        30);
                switched |= 8;
            }
        }
    }

    if (!mPorchItemName_ArmorHead_d.isEmpty() && !*mUnequipArmorHead_d) {
        bool need_head_b = false;
        if (!mPorchItemName_ArmorUpper_d.isEmpty()) {
            need_head_b =
                act::needsArmorHeadB(mPorchItemName_ArmorHead_d, mPorchItemName_ArmorUpper_d);
        } else if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            const auto* equipped = data_mgr->getEquippedItemName(ui::PouchItemType::ArmorHead);
            if (equipped && !equipped->isEmpty())
                need_head_b = act::needsArmorHeadB(mPorchItemName_ArmorHead_d, *equipped);
        }
        if (doSwitch(mPorchItemName_ArmorHead_d, need_head_b))
            switched |= 0x10;
    } else if (*mUnequipArmorHead_d) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            if (auto* create_mgr = act::CreatePlayerEquipActorMgr::instance()) {
                data_mgr->unequipAll(ui::PouchItemType::ArmorHead);
                create_mgr->requestCreateDefaultArmor(s32(act::CreateEquipmentSlot::ArmorHead),
                                                      Caller);
                switched |= 0x10;
            }
        }
    } else if (!mPorchItemName_ArmorUpper_d.isEmpty() || *mUnequipArmorUpper_d) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            const auto* head = data_mgr->getEquippedItem(ui::PouchItemType::ArmorHead);
            if (head && head->isInInventory() && act::isArmorHeadMantleType2(head->getName())) {
                if (auto* create_mgr = act::CreatePlayerEquipActorMgr::instance()) {
                    if (!mPorchItemName_ArmorUpper_d.isEmpty() &&
                        act::isArmorUpperNotUseMantleType0(mPorchItemName_ArmorUpper_d)) {
                        create_mgr->requestCreateArmorHeadB(head->getName(), head->getValue(),
                                                            Caller);
                    } else {
                        create_mgr->requestCreateArmor(head->getName(), head->getValue(), Caller);
                    }
                }
            }
        }
    }

    if (!mPorchItemName_ArmorUpper_d.isEmpty() && !*mUnequipArmorUpper_d) {
        if (doSwitch(mPorchItemName_ArmorUpper_d, false))
            switched = 1;
    } else if (*mUnequipArmorUpper_d) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            if (auto* create_mgr = act::CreatePlayerEquipActorMgr::instance()) {
                data_mgr->unequipAll(ui::PouchItemType::ArmorUpper);
                create_mgr->requestCreateDefaultArmor(s32(act::CreateEquipmentSlot::ArmorUpper),
                                                      Caller);
                switched = 1;
            }
        }
    }

    bool player_check_needed = false;
    if (!mPorchItemName_ArmorLower_d.isEmpty() && !*mUnequipArmorLower_d) {
        player_check_needed = doSwitch(mPorchItemName_ArmorLower_d, false);
    } else if (*mUnequipArmorLower_d) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance()) {
            if (auto* create_mgr = act::CreatePlayerEquipActorMgr::instance()) {
                data_mgr->unequipAll(ui::PouchItemType::ArmorLower);
                create_mgr->requestCreateDefaultArmor(s32(act::CreateEquipmentSlot::ArmorLower),
                                                      Caller);
                player_check_needed = true;
            }
        }
    }

    if (player_check_needed || switched != 0) {
        if (!act::PlayerInfo::instance() || !act::PlayerInfo::instance()->getPlayer()) {
            setFailed();
            return;
        }
    }

    if (!mPorchItemName_Arrow_d.isEmpty()) {
        if (auto* data_mgr = ui::PauseMenuDataMgr::instance())
            data_mgr->switchEquipment(mPorchItemName_Arrow_d);
    }
}

void SwitchPlayerEquipment::leave_() {
    ksys::act::ai::Action::leave_();
}

void SwitchPlayerEquipment::loadParams_() {
    getDynamicParam(&mUnequipWeapon_d, "UnequipWeapon");
    getDynamicParam(&mUnequipShield_d, "UnequipShield");
    getDynamicParam(&mUnequipBow_d, "UnequipBow");
    getDynamicParam(&mUnequipArmorHead_d, "UnequipArmorHead");
    getDynamicParam(&mUnequipArmorUpper_d, "UnequipArmorUpper");
    getDynamicParam(&mUnequipArmorLower_d, "UnequipArmorLower");
    getDynamicParam(&mPorchItemName_Weapon_d, "PorchItemName_Weapon");
    getDynamicParam(&mPorchItemName_Shield_d, "PorchItemName_Shield");
    getDynamicParam(&mPorchItemName_Bow_d, "PorchItemName_Bow");
    getDynamicParam(&mPorchItemName_ArmorHead_d, "PorchItemName_ArmorHead");
    getDynamicParam(&mPorchItemName_ArmorUpper_d, "PorchItemName_ArmorUpper");
    getDynamicParam(&mPorchItemName_ArmorLower_d, "PorchItemName_ArmorLower");
    getDynamicParam(&mPorchItemName_Arrow_d, "PorchItemName_Arrow");
}

bool SwitchPlayerEquipment::switchEquipmentByName(const sead::SafeString& name) {
    if (name.isEmpty())
        return false;

    if (!act::PlayerInfo::instance() || !act::PlayerInfo::instance()->getPlayer())
        return false;

    auto* create_mgr = act::CreatePlayerEquipActorMgr::instance();
    if (!create_mgr)
        return false;

    auto* data_mgr = ui::PauseMenuDataMgr::instance();
    if (!data_mgr)
        return false;

    auto* player = act::PlayerInfo::instance()->getPlayer();

    if (name.comparen("Weapon_Default_", sizeof("Weapon_Default_") - 1) == 0) {
        player->switchEquipment(name, 30);
    } else {
        s32 value = 0;
        act::WeaponModifierInfo modifier{};
        if (!data_mgr->switchEquipment(name, &value, &modifier))
            return false;
        create_mgr->requestCreateWeapon(name, value, &modifier, Caller);
    }

    return true;
}

bool SwitchPlayerEquipment::doSwitch(const sead::SafeString& name, bool is_head_b) {
    if (name.isEmpty())
        return false;

    if (!act::PlayerInfo::instance() || !act::PlayerInfo::instance()->getPlayer())
        return false;

    auto* create_mgr = act::CreatePlayerEquipActorMgr::instance();
    if (!create_mgr)
        return false;

    auto* data_mgr = ui::PauseMenuDataMgr::instance();
    if (!data_mgr)
        return false;

    // The original fetches the player again here even though the result is unused.
    act::PlayerInfo::instance()->getPlayer();

    if (name.comparen("Armor_Default_", sizeof("Armor_Default_") - 1) == 0) {
        create_mgr->requestCreateArmor(name, -1, Caller);
    } else {
        s32 value = -1;
        if (!data_mgr->switchEquipment(name, &value, nullptr))
            return false;
        if (is_head_b)
            create_mgr->requestCreateArmorHeadB(name, value, Caller);
        else
            create_mgr->requestCreateArmor(name, value, Caller);
    }

    return true;
}

void SwitchPlayerEquipment::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mIsFirstCalc) {
        mIsFirstCalc = false;
        return;
    }

    if (!act::CreatePlayerEquipActorMgr::instance()->areAllWeaponActorsReady())
        return;

    if (!mHasSetPlayerFlag) {
        if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
            player->mEquipChangeLock.lock();
            player->mEquipFlags |= 0x20;
            player->mEquipChangeLock.unlock();
        }
        mHasSetPlayerFlag = true;
    }

    setFinished();
}

}  // namespace uking::action
