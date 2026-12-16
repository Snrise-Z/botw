#include "Game/OnUiActorMgr.h"

#include <math/seadMatrix.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPauseMenuPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(OnUiActorMgr)

/// Static UI player camera data. The per-direction yaw angles live at +0x84 and the default camera
/// parameters at +0x1f0. The values are not understood yet; only the memory layout is needed by the
/// decompiled callers.
KSYS_VISIBILITY_HIDDEN f32 sUiPlayerCameraData[0x140];

namespace {

constexpr s32 cYawAngleBase = 0x84 / sizeof(f32);
constexpr s32 cCameraParamBase = 0x1f0 / sizeof(f32);

}  // namespace

void OnUiActorMgr::setPlayerIfUnset(uking::act::PauseMenuPlayer* player) {
    if (!mPlayer)
        mPlayer = player;
}

void OnUiActorMgr::destroyActorsOnStageUnload() {
    if (mPlayerArmors) {
        delete mPlayerArmors;
        mPlayerArmors = nullptr;
    }

    if (mPlayer) {
        mPlayer->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        mPlayer = nullptr;
    }

    if (mFairyLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mFairyLink, &accessor);
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        mFairyLink.reset();
    }

    mFlags = 0;
}

void OnUiActorMgr::applyItemResistLevelsToPlayer() {
    const s32 hot = ksys::gdt::getFlag_Item_HotLevelAdd(false);
    const s32 cold = ksys::gdt::getFlag_Item_ColdResistLevelAdd(false);
    const s32 burn = ksys::gdt::getFlag_Item_BurnLevelAdd(false);

    if (hot >= 1) {
        if (auto* player = mPlayer) {
            player->clearItemResistLevels();
            player->mHotResistLevel = hot;
        }
    } else if (cold >= 1) {
        if (auto* player = mPlayer) {
            player->clearItemResistLevels();
            player->mColdResistLevel = cold;
        }
    } else if (burn >= 1) {
        if (auto* player = mPlayer) {
            player->clearItemResistLevels();
            player->mBurnResistLevel = burn;
        }
    } else if (auto* player = mPlayer) {
        player->clearItemResistLevels();
    }
}

// NON_MATCHING: the compiler interleaves the rotation-matrix construction with the matrix multiply
// and schedules the copy of the default camera parameters differently; the instruction sequence is
// otherwise identical.
void OnUiActorMgr::setupPlayerActorEquipment() {
    applyItemResistLevelsToPlayer();
    copyPlayerStateToUiPlayer();
    createPlayerWeaponActors();
    equipPlayerArmorsAndPortableUnit();

    if (mPlayerArmors)
        mPlayerArmors->x_36();

    mUiPlayerOffset.set(30.0f, 30.0f, -1.0f);
    mFlags |= 0x10;

    if (mPlayer) {
        const f32 angle =
            sUiPlayerCameraData[cYawAngleBase + mPlayer->mItemHoldMode] * 0.017453292f;
        sead::Matrix34f rot;
        rot.makeR(sead::Vector3f(0.0f, angle, 0.0f));
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        mtx.setMul(mtx, rot);
        mPlayer->setMtx(mtx, true, true);
        mPlayer->nullsub_4648();
    }

    if (!(mFlags & 8)) {
        mUiPlayerPos.set(sUiPlayerCameraData[cCameraParamBase + 0],
                         sUiPlayerCameraData[cCameraParamBase + 1],
                         sUiPlayerCameraData[cCameraParamBase + 2]);
        mUiPlayerAt.set(sUiPlayerCameraData[cCameraParamBase + 3],
                        sUiPlayerCameraData[cCameraParamBase + 4],
                        sUiPlayerCameraData[cCameraParamBase + 5]);
        mUiPlayerFovy = sUiPlayerCameraData[cCameraParamBase + 6];
    }
}

// NON_MATCHING: the compiler schedules the TriggerParam buffer load and the SafeString temporary
// construction in a different order; the instruction sequence is otherwise identical.
void OnUiActorMgr::equipPlayerArmorsAndPortableUnit() {
    if (!mPlayer || !mPlayerArmors)
        return;

    auto* player_info = uking::act::PlayerInfo::instance();
    if (!player_info)
        return;

    auto* player = player_info->getPlayer();
    if (!player)
        return;

    sead::FixedSafeString<64> name;
    for (s32 slot = 0; slot < 3; ++slot) {
        player->getArmorNameOrDefault(slot, &name);
        mArmorDyeColor = player->getArmorDyeColorMaybe(slot);
        equipArmor(name, false);
    }

    bool has_portable_unit = false;
    if (auto* mgr = ksys::gdt::Manager::instance()) {
        auto& param = mgr->getParam();
        param.get().getBuffer()->getBool2(&has_portable_unit, "IsGet_PortableUnit",
                                          param.shouldCheckPermissions(), true);
    }

    if (has_portable_unit) {
        equipArmor("Armor_Default_Extra_00", false);
        equipArmor("Armor_Default_Extra_01", false);
        equipArmor("Item_Conductor", false);
    }
}

void OnUiActorMgr::setLayerEnabled(bool enabled) {
    if (enabled) {
        if (auto* layer = agl::lyr::Renderer::instance()->getLayer(10))
            layer->setEnable(true);
        return;
    }

    mFlags |= 0x20;
    if (mFairyLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mFairyLink, &accessor);
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }

    if (auto* layer = agl::lyr::Renderer::instance()->getLayer(10))
        layer->setEnable(false);
}

void OnUiActorMgr::setItemHoldMode(bool enabled) {
    if (auto* player = mPlayer) {
        player->mItemHoldMode = enabled;
        if (!enabled) {
            player->mGrabbedItemIndex = 0;
            mFlags &= 0xf7;
            return;
        }
    } else if (!enabled) {
        mFlags &= 0xf7;
        return;
    }

    mFlags |= 0x8;
}

// NON_MATCHING: the compiler uses a different addressing form for the yaw angle lookup and
// schedules the matrix construction and the stores to the actor matrix differently; the logic
// and results are identical.
void OnUiActorMgr::updatePlayerRotation() {
    if (!mPlayer)
        return;

    const u32 idx = (mFlags >> 3) & 1;
    const f32* yaw_angles = &sUiPlayerCameraData[cYawAngleBase];
    const f32 angle = yaw_angles[idx] * 0.017453292f;

    sead::Matrix34f rot;
    rot.makeR(sead::Vector3f(0.0f, angle, 0.0f));
    sead::Matrix34f mtx = sead::Matrix34f::ident;
    mtx.setMul(rot, mtx);
    auto* player = mPlayer;
    player->getMtx() = mtx;
    player->nullsub_4648();
}

void OnUiActorMgr::setUiPlayerEnvGaugeValue(const u32* value) {
    if (mPlayer && mPlayer->getChemicalStuff()) {
        auto* chemical = mPlayer->getChemicalStuff();
        chemical->mUiPlayerEnvGaugeValue = *value;
    }
}

// NON_MATCHING: the compiler places the message-type temporary at a different stack offset; the
// logic and calls are identical.
void OnUiActorMgr::setUiPlayerGrabbedItemIndex(const u32* index) {
    if (!mPlayer)
        return;

    mPlayer->mGrabbedItemIndex = *index;
    mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(), ksys::MessageType(0x08000091),
                               nullptr, true);
}

// NON_MATCHING: the compiler places the message-type temporary for the CookResult branch at a
// different stack offset; the logic and calls are identical.
void OnUiActorMgr::playUseItemAnim(const char* name) {
    if (!mPlayer)
        return;

    mPlayer->getWeapons()->mLinks[0].mIsActive = true;
    mPlayer->getWeapons()->mLinks[1].mIsActive = true;
    mPlayer->getWeapons()->mLinks[2].mIsActive = true;

    {
        auto* player = mPlayer;
        uking::act::Weapon::ActionRequest request;
        request.action = 5;
        uking::ai::requestEquippedWeaponAction(player, 2, request);
    }

    constexpr u32 cMessageBase = 0x08000093;

    if (sead::SafeString(name) == "Item_Cook_O_02") {
        mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                   ksys::MessageType(cMessageBase + 3), nullptr, true);
        return;
    }

    if (auto* info = ksys::act::InfoData::instance()) {
        if (info->hasTag(name, ksys::act::tags::Fairy)) {
            if (mFairyLink.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mFairyLink, &accessor);
                accessor.wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
            }
            if (!mPlayer)
                return;
            mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                       ksys::MessageType(cMessageBase + 5), nullptr, true);
            return;
        }

        if (info->hasTag(name, ksys::act::tags::DrinkItem)) {
            mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                       ksys::MessageType(cMessageBase + 4), nullptr, true);
            return;
        }

        if (info->hasTag(name, ksys::act::tags::CookBizarre)) {
            mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                       ksys::MessageType(cMessageBase + 2), nullptr, true);
            return;
        }

        if (info->hasTag(name, ksys::act::tags::CookSkewer)) {
            mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                       ksys::MessageType(cMessageBase + 1), nullptr, true);
            return;
        }

        if (info->hasTag(name, ksys::act::tags::CookDish)) {
            mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                       ksys::MessageType(cMessageBase), nullptr, true);
            return;
        }

        const char* profile;
        info->getActorProfile(&profile, name);
        if (sead::SafeString(profile) == "CookResult") {
            mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                       ksys::MessageType(cMessageBase), nullptr, true);
            return;
        }
    }

    mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(), ksys::MessageType(cMessageBase - 1),
                               nullptr, true);
}

bool OnUiActorMgr::requestEquipItem(const sead::SafeString& name, s32 dye_color, bool x) {
    if (mFlags & 0x4)
        return false;

    mName.copy(name);
    if (!mPlayer->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Invisible)) {
        if (mName.findIndex("Arrow") != -1) {
            mTxTransceiver.sendMessage(*mPlayer->getMesTransceiverId(),
                                       ksys::MessageType(0x04000002), nullptr, true);
        }
    }

    mArmorDyeColor = dye_color;
    mFlags |= 0x4;
    return true;
}

void OnUiActorMgr::equipItemByName(const sead::SafeString& name) {
    if (name == "Armor_Default_Head" || name == "Armor_Default_Upper" ||
        name == "Armor_Default_Lower" || name == "Armor_Default_Extra_00" ||
        name == "Armor_Default_Extra_01" || name == "Item_Conductor") {
        equipArmor(name, true);
        return;
    }

    if (name.findIndex("Weapon_Default_Right") != -1 ||
        name.findIndex("Weapon_Default_Left") != -1 || name.findIndex("Weapon_Default_Bow") != -1) {
        equipWeapon(name);
        return;
    }

    const char* profile;
    ksys::act::InfoData::instance()->getActorProfile(&profile, name.cstr());
    sead::FormatFixedSafeString<32> profile_str(profile);
    if (profile_str.findIndex("Armor") != -1) {
        equipArmor(name, true);
        return;
    }
    if (profile_str.findIndex("Weapon") != -1) {
        equipWeapon(name);
        return;
    }
}

void OnUiActorMgr::releaseUiPlayer() {
    if (mPlayer) {
        if (auto* weapons = mPlayer->getWeapons())
            weapons->deleteAllWeapons(ksys::act::BaseProc::DeleteReason::Normal);

        if (mSwordHandle.isAllocatedOrFailed())
            mSwordHandle.deleteProc();
        if (mShieldHandle.isAllocatedOrFailed())
            mShieldHandle.deleteProc();
        if (mBowHandle.isAllocatedOrFailed())
            mBowHandle.deleteProc();
    }

    if (mPlayer && mPlayerArmors)
        mPlayerArmors->reset();

    mName.copy(sead::SafeString::cEmptyString);
    mUiPlayerState = 4;
    mFlags &= ~1;

    if (mPlayer) {
        mPlayer->mStaminaExhausted = 0;
        mPlayer->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
        mPlayer->getXLink()->mFlags &= ~4;
        mPlayer->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }

    uking::ui::Manager::instance()->mPauseMenuFlags &= ~0x400000000000;
}

}  // namespace uking