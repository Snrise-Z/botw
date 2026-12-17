#include "Game/Actor/Player/actPlayerBase.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "KingSystem/ActorSystem/actInfoData.h"

namespace uking::act {

const f32 cPlayerCastRadius = 0.35f;
const f32 cWaterFallClimbOffsetY = 1.4f;
const u32 cYawIdxMask = 0xffffffff;
const f32 cYawIdxToDegrees = 360.0f / 4294967296.0f;

void PlayerBase::switchEquipment(const sead::SafeString& slot, int frames, int x,
                                 const uintptr_t& y) {
    mPendingEquipChangeLock.lock();

    if (slot == "Armor_Default_Upper") {
        mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::ArmorUpper)].copy(slot);
        mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::ArmorUpper)] = -1;
    } else if (slot == "Armor_Default_Lower") {
        mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::ArmorLower)].copy(slot);
        mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::ArmorLower)] = -1;
    } else if (slot == "Weapon_Default_Left") {
        mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::WeaponShield)].copy(slot);
        mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::WeaponShield)] = 0;
        mPendingWeaponChangeFlags[static_cast<s32>(CreateEquipmentSlot::WeaponShield)] = true;
    } else if (slot == "Weapon_Default_Bow") {
        mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::WeaponBow)].copy(slot);
        mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::WeaponBow)] = 0;
        mPendingWeaponChangeFlags[static_cast<s32>(CreateEquipmentSlot::WeaponBow)] = true;
    } else if (slot == "Weapon_Default_Right") {
        mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::WeaponSword)].copy(slot);
        mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::WeaponSword)] = 0;
        mPendingWeaponChangeFlags[static_cast<s32>(CreateEquipmentSlot::WeaponSword)] = true;
    } else {
        const char* profile_raw;
        if (ksys::act::InfoData::instance()->getActorProfile(&profile_raw, slot.cstr())) {
            sead::SafeString profile = profile_raw;
            if (profile == "ArmorHead") {
                mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::ArmorHead)].copy(
                    slot);
                mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::ArmorHead)] = x;
            } else if (profile == "ArmorUpper") {
                mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::ArmorUpper)].copy(
                    slot);
                mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::ArmorUpper)] = x;
            } else if (profile == "ArmorLower") {
                mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::ArmorLower)].copy(
                    slot);
                mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::ArmorLower)] = x;
            } else if (profile == "WeaponShield") {
                mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::WeaponShield)].copy(
                    slot);
                mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::WeaponShield)] =
                    frames;
                mPendingWeaponChangeFlags[static_cast<s32>(CreateEquipmentSlot::WeaponShield)] =
                    true;
                mPendingWeaponChangeValueShield = y;
            } else if (profile == "WeaponBow") {
                mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::WeaponBow)].copy(
                    slot);
                mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::WeaponBow)] =
                    frames;
                mPendingWeaponChangeFlags[static_cast<s32>(CreateEquipmentSlot::WeaponBow)] = true;
                mPendingWeaponChangeValueBow = y;
            } else {
                mPendingEquipChangeNames[static_cast<s32>(CreateEquipmentSlot::WeaponSword)].copy(
                    slot);
                mPendingEquipChangeFrames[static_cast<s32>(CreateEquipmentSlot::WeaponSword)] =
                    frames;
                mPendingWeaponChangeFlags[static_cast<s32>(CreateEquipmentSlot::WeaponSword)] =
                    true;
                mPendingWeaponChangeValueSword = y;
            }
        }
    }

    mPendingEquipChangeLock.unlock();
}

}  // namespace uking::act
