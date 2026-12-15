#include "Game/OnUiActorMgr.h"

#include <math/seadMatrix.h>

#include "Game/Actor/Player/actPauseMenuPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/UI/uiManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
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

// NON_MATCHING: sead's Matrix34f::makeR builds the rotation matrix directly, whereas the original
// builds it as identity * rotation, so the matrix setup is a different instruction sequence. The
// copy of the default camera parameters is also widened (one pair of word moves instead of two
// unrelated word moves).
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
            sUiPlayerCameraData[cYawAngleBase + mPlayer->mFacingYawIdx] * 0.017453292f;
        sead::Matrix34f mtx;
        mtx.makeR(sead::Vector3f(0.0f, angle, 0.0f));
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