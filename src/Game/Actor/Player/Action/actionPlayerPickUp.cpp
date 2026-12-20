#include "Game/Actor/Player/Action/actionPlayerPickUp.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::action {

namespace {
/// The player is a combat actor in the original class hierarchy, which is not modelled yet: our
/// PlayerBase derives from Actor directly. All actor classes start at offset 0, so the cast is a
/// no-op.
uking::act::CombatActor* asCombatActor(uking::act::Player* player) {
    return reinterpret_cast<uking::act::CombatActor*>(player);
}
}  // namespace

PlayerPickUp::PlayerPickUp(const InitArg& arg) : PlayerAction(arg) {}

PlayerPickUp::~PlayerPickUp() = default;

bool PlayerPickUp::init_(sead::Heap* heap) {
    return PlayerAction::init_(heap);
}

// NON_MATCHING: only codegen differences -- the player pointer and the weapon type are held in
// different registers and one conditional branch is laid out with a different offset; the calls,
// conditions and return paths are identical.
void PlayerPickUp::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 1;
    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x20;
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("Wait", true, -1.0f);

    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = false;

    {
        ksys::act::BaseProcLink link;
        if (!ksys::act::Attention::instance()->getAttentionTargetActor(&link))
            return;
        if (!ksys::act::isWeaponProfile(&link))
            return;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);

        if (!ksys::gdt::isGetSameGroupActorName(accessor.getName(), false)) {
            static_cast<uking::act::Player*>(mActor)->mIsChildActorReady = true;
        } else {
            const s32 weaponType = uking::act::Weapon::getWeaponType(accessor);
            auto* player = static_cast<uking::act::Player*>(mActor);

            if (player->mEquippedWeaponCutTypeMaybe == 0 && (player->mPlayerFlags0 & 8) != 0) {
                if (weaponType == 0) {
                    player->setWeaponPartialAnimBones();
                    static_cast<uking::act::Player*>(mActor)->playSlot2AS("ItemEquipRight", -1.0f);
                } else if (weaponType == 4) {
                    player->setUpperBodyPartialBonesLeftMaybe();
                    static_cast<uking::act::Player*>(mActor)->playSlot2AS("ItemEquipLeft", -1.0f);
                } else {
                    player->setUpperBodyPartialBonesBothMaybe();
                    static_cast<uking::act::Player*>(mActor)->playSlot2AS("ItemEquipBoth", -1.0f);
                }
            } else if (player->mEquipmentTypeName == player->getEquipmentTypeName(1)) {
                if (weaponType != 4 || player->mEquippedWeaponCutTypeMaybe != 0) {
                    player->setWeaponPartialAnimBones();
                    static_cast<uking::act::Player*>(mActor)->playSlot2AS("ItemEquipRight", -1.0f);
                }
            } else if ((player->mPlayerFlags0 & 8) == 0) {
                player->startUnequipItem();
            } else if (weaponType != 0) {
                player->setUpperBodyPartialBonesLeftMaybe();
                static_cast<uking::act::Player*>(mActor)->playSlot2AS("ItemEquipLeft", -1.0f);
            }
        }
    }
}

void PlayerPickUp::leave_() {}

// NON_MATCHING: only codegen differences -- the player pointer is held in a different register
// and re-loaded from the actor at different points, and the type checks in the sword and
// remaining-weapon branches are laid out in a different order; the calls, conditions and stored
// values are identical.
void PlayerPickUp::calc_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }

    static_cast<uking::act::Player*>(mActor)->actionCommon();

    if (static_cast<uking::act::Player*>(mActor)->isPlayingWeaponOrItemEquipAS())
        return;
    if (isFinished() || isFailed())
        return;

    ksys::act::BaseProcLink link;
    ksys::act::Attention::instance()->getAttentionTargetActor(&link);

    if (!ksys::act::isWeaponProfile(&link)) {
        setFinished();
        return;
    }

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);

        static_cast<uking::act::Player*>(mActor)->equipWeaponFromLink(
            uking::act::getEquipSlotFromWeaponAcc(accessor), &link, true, true);

        static_cast<uking::act::Player*>(mActor)->mTargetActionEnabled = true;
        ksys::act::Attention::instance()->setTargetActionEnabled(
            &static_cast<uking::act::Player*>(mActor)->mTargetActionEnabled);

        if (static_cast<uking::act::Player*>(mActor)->mIsChildActorReady) {
            auto* player = static_cast<uking::act::Player*>(mActor);
            if (uking::act::Weapon::getWeaponType(accessor) == 4) {
                const s32 cutType = player->mEquippedWeaponCutTypeMaybe;
                if (cutType == 1 || cutType == 2) {
                    auto* weapon = player->getWeapons()->getEquippedWeapon(
                        uking::act::getPlayerSwordSlotIndex(player));
                    if (sead::DynamicCast<uking::act::Weapon>(weapon))
                        player->switchEquipment("Weapon_Default_Right", 30, -1);
                    asCombatActor(static_cast<uking::act::Player*>(mActor))
                        ->resetEquippedWeaponLink(0);
                }
            } else if (uking::act::Weapon::getWeaponType(accessor) == 1 ||
                       uking::act::Weapon::getWeaponType(accessor) == 2) {
                auto* weapon = player->getWeapons()->getEquippedWeapon(
                    uking::act::getPlayerShieldSlotIndex(player));
                if (sead::DynamicCast<uking::act::Weapon>(weapon))
                    player->switchEquipment("Weapon_Default_Left", 30, -1);
                asCombatActor(static_cast<uking::act::Player*>(mActor))->resetEquippedWeaponLink(1);
            }
        } else if (uking::act::Weapon::getWeaponType(accessor) == 3) {
            auto* player = static_cast<uking::act::Player*>(mActor);
            player->mEquipmentTypeName.copy(player->getEquipmentTypeName(3));
            player->cancelBowCharge();
            player->getWeapons()->setSlotActive(2, false);
        } else if (uking::act::Weapon::getWeaponType(accessor) == 4) {
            auto* player = static_cast<uking::act::Player*>(mActor);
            const s32 cutType = player->mEquippedWeaponCutTypeMaybe;
            if (cutType == 1 || cutType == 2) {
                auto* weapon = player->getWeapons()->getEquippedWeapon(
                    uking::act::getPlayerSwordSlotIndex(player));
                if (sead::DynamicCast<uking::act::Weapon>(weapon))
                    player->switchEquipment("Weapon_Default_Right", 30, -1);
                asCombatActor(static_cast<uking::act::Player*>(mActor))->resetEquippedWeaponLink(0);
                player->mEquippedWeaponCutTypeMaybe = -1;
            } else if (cutType == 0) {
                player->mEquipmentTypeName.copy(player->getEquipmentTypeName(1));
            }
            player->drawShield();
        } else {
            auto* player = static_cast<uking::act::Player*>(mActor);
            if (uking::act::Weapon::getWeaponType(accessor) == 1 ||
                uking::act::Weapon::getWeaponType(accessor) == 2) {
                auto* weapon = player->getWeapons()->getEquippedWeapon(
                    uking::act::getPlayerShieldSlotIndex(player));
                if (sead::DynamicCast<uking::act::Weapon>(weapon))
                    player->switchEquipment("Weapon_Default_Left", 30, -1);
                asCombatActor(static_cast<uking::act::Player*>(mActor))->resetEquippedWeaponLink(1);
            }
            player->mEquipmentTypeName.copy(player->getEquipmentTypeName(1));
            player->getWeapons()->setSlotActive(0, false);
            player->mEquipmentChangeTimer.reset(15.0f);
            player->resetWeaponThrowState();
        }
    }

    setFinished();
}

bool PlayerPickUp::isChangeable() const {
    return false;
}

}  // namespace uking::action
