#include "Game/Actor/Player/actPlayerBase.h"

#include <controller/seadController.h>
#include <mc/seadCoreInfo.h>

#include "Game/MagneMgr.h"

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Damage/actDamageMgrPlayer.h"
#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/Player/actPlayerClimbPhysics.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/Player/actPlayerRagdollPhysics.h"
#include "Game/Actor/System/actMotorcycleMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/Actor/actWeapon.h"
#include "Game/Event/EventMgr.h"
#include "Game/RayCastHelper.h"
#include "Game/RuneMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPlayer.h"
#include "KingSystem/System/MaskController.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

const f32 cPlayerCastRadius = 0.35f;
const f32 cWaterFallClimbOffsetY = 1.4f;
const u32 cYawIdxMask = 0xffffffff;

/// Maximum horizontal distance the rideable actor may move in one frame for the player to be
/// able to mount it.
const f32 cMountAnimalMaxMoveDist = 5.27f;
/// Stamina rate applied while slow motion is active. It is a plain global rather than a constant
/// so that the compiler keeps the original's read from memory instead of folding it away.
f32 cSlowTimeStaminaDeltaRate = 1.0f;
/// Runestone id of the "remote bomb" rune variants selected by RuneMgr::isSelectedRune().
const s32 cRuneRemoteBomb = 5;
/// Number of frames the slow time requester stays active after a slow time was consumed.
const f32 cSlowTimeRequesterDuration = 30.0f;
/// Duration requestAlphaMaybe uses when the requested alpha is above the current model opacity.
/// It is a plain global rather than a constant so that the compiler keeps the original's read
/// from memory instead of folding it away.
f32 cAlphaChangeDurationFast = 0.05f;
/// Duration requestAlphaMaybe uses when the requested alpha is at or below the current model
/// opacity.
f32 cAlphaChangeDurationSlow = 0.1f;

// NON_MATCHING: only codegen differences -- register allocation and branch layout; the
// destructor of the accessor is emitted at a different point.
bool PlayerBase::isRidingMotorcycle() {
    auto* ride_info = getRideInfo();
    if (!ride_info || !(ride_info->mRideState & 1))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&ride_info->mRiddenActorLink, &accessor))
        return false;

    // 0xb is the animal type of the Master Cycle Zero.
    return accessor.getRiddenAnimalTypeMaybe() == 0xb;
}

void PlayerBase::clearSlowTimeRequester() {
    mSlowTimeRequesterLock.lock();
    mSlowTimeRequested = false;
    mAttentionTargetLink.reset();
    mSlowTimeRequesterName = "";
    mSlowTimeRequesterLock.unlock();
}

// NON_MATCHING: only codegen differences -- the argument checks are emitted in a different order
// and the link is copied with the temporaries arranged differently.
bool PlayerBase::getSlowTimeRequesterLink(ksys::act::BaseProcLink* out) const {
    if (!out)
        return false;
    if (!(mPlayerFlags0 & 0x4000))
        return false;

    *out = mAttentionTargetLink;
    return true;
}

void PlayerBase::setNewPlayerMtx(const sead::Matrix34f& mtx) {
    mNewPlayerMtxLock.lock();
    mNewPlayerMtx = mtx;
    mStateLock.lock();
    mStateFlags2 |= 0x80;
    mStateLock.unlock();
    mNewPlayerMtxLock.unlock();
}

void PlayerBase::addPendingLifeDelta(s32 delta) {
    const s32 core = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());
    mPendingLifeDelta[core] += delta;
}

void PlayerBase::addPendingLifeDeltaMaxLife() {
    const f32 max_life = static_cast<f32>(PlayerInfo::instance()->getMaxLifeFromPlayerActor());
    const s32 core = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());
    mPendingLifeDelta[core] =
        static_cast<s32>(max_life + static_cast<f32>(mPendingLifeDelta[core]));
}

s32 PlayerBase::getStaminaTiredState(f32 threshold) const {
    if (threshold < 0.0f)
        threshold = PlayerInfo::instance()->getStaminaCurrentMax();

    const f32 tired_value = getParam()->getRes().mGParamList->getPlayer()->mEnergyTiredValue.ref();
    if (threshold > tired_value)
        return 0;
    return threshold > 0.0f ? 1 : 2;
}

void PlayerBase::addPendingStaminaDeltaPerFrame(f32 delta, bool ignore_slow_time) {
    f32 value = delta * (1.0f / 30.0f);
    if (!ignore_slow_time && ksys::VFR::instance()->isSlowTimeActive())
        value *= cSlowTimeStaminaDeltaRate;

    const s32 core = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());
    mPendingStaminaDelta[core] += value;
}

void PlayerBase::addStaminaDelta(f32 delta) {
    const s32 core = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());
    mPendingStaminaDelta[core] += delta;
}

void PlayerBase::addPendingStaminaDeltaMaxStamina() {
    const f32 max_stamina = PlayerInfo::instance()->getMaxStamina();
    const s32 core = static_cast<s32>(sead::CoreInfo::getCurrentCoreId());
    mPendingStaminaDelta[core] += max_stamina;
}

void PlayerBase::setModelOpacityDirtyMaybe() {
    mModelOpacityLock.lock();
    mModelOpacityDirty = true;
    mModelOpacityLock.unlock();
}

void PlayerBase::requestAlignToRiderAttachBoneViaIPlayer() {
    mRiderAlignLock.lock();
    mRequestAlignToRiderAttachBone = true;
    mRiderAlignLock.unlock();
}

// NON_MATCHING: only codegen differences -- the compiler computes the result first and then
// selects between the two return values instead of branching to a shared return.
s32 PlayerBase::getAttackCutType() {
    if (!(mPlayerFlags4 & 0x8000))
        return 0;

    if (mEquippedWeaponCutTypeMaybe == 0)
        return 1;

    if (!isHoldingKatana())
        return 0;

    return 2;
}

void PlayerBase::clearStatusEffectValues(bool keep_extra_life_and_energy) {
    mItemStatusEffectLock.lock();

    mItemClimbVelRate = 0.0f;
    mItemClimbVelTime = 0.0f;
    mItemSwimVelRate = 0.0f;
    mItemSwimVelTime = 0.0f;
    mItemVelRate = 0.0f;
    mItemVelTime = 0.0f;
    if (!keep_extra_life_and_energy) {
        mExtraEnergy = 0.0f;
        mExtraEnergyTime = 0.0f;
        mExtraLife = 0;
        mExtraLifeTime = 0.0f;
    }

    mItemAttackRate = 0;
    mItemAttackTime = 0.0f;
    mItemDefenceRate = 0;
    mItemDefenceTime = 0.0f;
    mItemHotLevelAdd = 0;
    mItemHotLevelAddTime = 0.0f;
    mItemColdResistLevelAdd = 0;
    mItemColdResistLevelAddTime = 0.0f;
    mItemBurnLevelAdd = 0;
    mItemBurnLevelAddTime = 0.0f;
    mItemFreezeLevelAdd = 0;
    mItemFreezeLevelAddTime = 0.0f;
    mItemElectricLevelAdd = 0;
    mItemElectricLevelAddTime = 0.0f;
    mItemLightningLevelAdd = 0;
    mItemLightningLevelAddTime = 0.0f;
    mItemNoiseRate = 0;
    mItemNoiseTime = 0.0f;

    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemVel(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemVelRate = static_cast<f32>(rate);
    mItemVelTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemSwimVel(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemSwimVelRate = static_cast<f32>(rate);
    mItemSwimVelTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemClimbVel(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemClimbVelRate = static_cast<f32>(rate);
    mItemClimbVelTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setExtraLife(s32 life, f32 time) {
    mItemStatusEffectLock.lock();
    mExtraLife = life;
    mExtraLifeTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setExtraEnergy(f32 energy, f32 time) {
    mItemStatusEffectLock.lock();
    mExtraEnergy = energy;
    mExtraEnergyTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemAttack(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemAttackRate = rate;
    mItemAttackTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemDefence(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemDefenceRate = rate;
    mItemDefenceTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemHotLevelAdd(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemHotLevelAdd = rate;
    mItemHotLevelAddTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemColdResistLevelAdd(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemColdResistLevelAdd = rate;
    mItemColdResistLevelAddTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemBurnLevelAdd(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemBurnLevelAdd = rate;
    mItemBurnLevelAddTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemFreezeLevelAdd(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemFreezeLevelAdd = rate;
    mItemFreezeLevelAddTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemElectricLevelAdd(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemElectricLevelAdd = rate;
    mItemElectricLevelAddTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemLightningLevelAdd(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemLightningLevelAdd = rate;
    mItemLightningLevelAddTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setItemNoise(s32 rate, f32 time) {
    mItemStatusEffectLock.lock();
    mItemNoiseRate = rate;
    mItemNoiseTime = time;
    mItemStatusEffectLock.unlock();
}

void PlayerBase::setWarpEffectValue(f32 value) {
    mWarpEffectValueLock.lock();
    mWarpEffectValueDirty = true;
    mWarpEffectValue = value;
    mWarpEffectValueLock.unlock();
}

// NON_MATCHING: only codegen differences -- register allocation, the shared timer-reset block and
// the branch scheduling differ.
void PlayerBase::cancelRunesAndItemsForEvent() {
    if (ksys::VFR::instance()->isSlowTimeActive() && !(mPlayerFlags7 & 0x80))
        stopSlowTime();

    // The rune/item state is already cancelled for this frame.
    if (mPlayerFlags7 & 0x10)
        return;

    if (isRidingHorse()) {
        auto* ride_info = getRideInfo();
        if (!ride_info->mRiddenActorLink.isAccessingSpecifiedProcUnsafe(ride_info->mOwner)) {
            auto* actor = sead::DynamicCast<ksys::act::Actor>(
                ride_info->mRiddenActorLink.getProc(nullptr, ride_info->mOwner));
            if (actor) {
                auto* ride_link = actor->getRiderLink();
                if (ride_link)
                    ride_link->mFlags |= 8;
            }
        }
    }

    if (getASList()->getCurrentASName(1, 1) == "ItemBombReady") {
        if (mIsRemoteBombSquareActive) {
            if (RuneMgr::instance()->isRemoteBombAlive(1))
                RuneMgr::instance()->removeRemoteBomb(1);
            mIsRemoteBombSquareActive = false;
        }
        if (mIsRemoteBombRoundActive) {
            if (RuneMgr::instance()->isRemoteBombAlive(0))
                RuneMgr::instance()->removeRemoteBomb(0);
            mIsRemoteBombRoundActive = false;
        }
    }

    auto* rune_mgr = RuneMgr::instance();
    if (rune_mgr->isTelescopeActive()) {
        rune_mgr->cancelRuneScopeState(this);
        mSlowTimeRequesterTimer.reset(cSlowTimeRequesterDuration);
        return;
    }
    if (rune_mgr->isScopeActive() && rune_mgr->isSelectedRune(cRuneRemoteBomb)) {
        rune_mgr->cancelRuneActiveState(this);
        mSlowTimeRequesterTimer.reset(cSlowTimeRequesterDuration);
        return;
    }

    auto* event = ksys::evt::Manager::instance()->getActiveEvent();
    if ((mStateFlags & 0x20000) && event != nullptr && (event->getFlagsDirect() & 0x80000000))
        return;

    if ((mPlayerFlags4 & 0x80000000) && (!(mPlayerStateFlags & 0x80) || (mIsInAir & 1))) {
        mIsSlowTimeRequesterActiveMaybe = true;
        return;
    }

    if (getASList()->getCurrentASName(1, 1) == "ParaEquipOff" ||
        (isParagliderOut() && (mIsInAir & 1))) {
        mIsSlowTimeRequesterActiveMaybe = true;
    }

    if ((mPlayerFlags5 & mIsInAir) & 1) {
        mIsSlowTimeRequesterActiveMaybe = true;
        return;
    }

    if (!(mIsInAir & 1) && !isRidingHorse() && !isClimbing() && !isOnLadder() && !isSwimming() &&
        !(mPlayerFlags3 & 0x100)) {
        sead::Vector3f start = mWaterFallBasePos;
        start.y += 0.5f;
        sead::Vector3f end = mWaterFallBasePos;
        end.y -= 3.5f;
        if (uking::act::rayCastSimple(start, end, nullptr, nullptr, nullptr, 0.5f))
            mSlowTimeRequesterCooldownTimer.reset(cSlowTimeRequesterDuration);
    }

    if (mPlayerFlags & 0x200000) {
        releaseCarriedObject(true);
        mSlowTimeRequesterTimer.reset(1.0f);
    }
}

// NON_MATCHING: only codegen differences -- register allocation, the branch layout and the
// placement of the accessor destructors differ.
bool PlayerBase::canMountAnimalMaybe() {
    if (!isRidingHorse() || getRiddenHorseGear() > 2)
        return false;

    // While riding a non-motorcycle animal, require that it is moving slowly enough.
    if (getRiddenAnimalType() == 0xb) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&getRideInfo()->mRiddenActorLink, &accessor))
            return false;

        const sead::Vector3f& vel = ksys::act::acc::getVelocity(accessor);
        const f32 speed_sq = vel.x * vel.x + vel.z * vel.z;
        const f32 max_move_dist = cMountAnimalMaxMoveDist / 30.0f;
        if (speed_sq > max_move_dist * max_move_dist)
            return false;
    }

    bool can_mount = false;
    ksys::act::ActorLinkConstDataAccess target;
    if (ksys::act::Attention::instance()->getAttentionTargetActor(
            static_cast<s32>(ksys::act::AttPriorityType::Enemy), 0, &target)) {
        if (target.isNPCProfile()) {
            can_mount = ksys::act::Attention::instance()->getAttentionTargetActionCode(
                            static_cast<s32>(ksys::act::AttPriorityType::Enemy), 0) ==
                        ksys::act::AttActionCode::Awake;
        }
    }

    return can_mount;
}

// NON_MATCHING: only codegen differences -- register allocation and the branch condition (the
// timers are compared with the unordered form in the original) differ.
bool PlayerBase::canStartEvent() {
    if (isRidingHorse()) {
        auto* ride_info = getRideInfo();
        if (!ride_info->mRiddenActorLink.isAccessingSpecifiedProcUnsafe(ride_info->mOwner)) {
            auto* actor = sead::DynamicCast<ksys::act::Actor>(
                ride_info->mRiddenActorLink.getProc(nullptr, ride_info->mOwner));
            if (actor) {
                auto* ride_link = actor->getRiderLink();
                if (ride_link && (ride_link->mFlags & 0x28))
                    return false;
            }
        }
    }

    auto* motorcycle_mgr = MotorcycleMgr::instance();
    if (motorcycle_mgr != nullptr && motorcycle_mgr->isMotorcycleActive() &&
        motorcycle_mgr->hasMotorcycle())
        return false;

    if (mIsSlowTimeRequesterActiveMaybe)
        return false;

    const f32 epsilon = 1.1920929e-07f;
    if (mSlowTimeRequesterTimer.value > epsilon)
        return false;
    return mSlowTimeRequesterCooldownTimer.value <= epsilon;
}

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

bool PlayerBase::isGroundForEvent() {
    if (mPlayerStateFlags & 0x2)
        return false;

    auto* damage_mgr = sead::DynamicCast<DamageMgr>(getDamageMgr());
    if (damage_mgr != nullptr && (damage_mgr->mCounterFlags & 0x4))
        return false;

    if (mPlayerFlags4 & 0x2)
        return false;

    if (mFlags & 0x20000)
        return false;

    if (getRagdollPhysicsConst()->mRagdollFlags & 0x40)
        return false;

    if (getRagdollPhysicsConst()->mRagdollFlags2 & 0x2)
        return false;

    if (mStateFlags & 0x80000000)
        return false;

    auto* controller = getCharacterController();
    if (controller != nullptr && controller->isTouchingGround())
        return false;

    if (isRidingHorse()) {
        auto* ride_info = getRideInfo();
        if (!ride_info->mRiddenActorLink.isAccessingSpecifiedProcUnsafe(ride_info->mOwner)) {
            auto* actor = sead::DynamicCast<ksys::act::Actor>(
                ride_info->mRiddenActorLink.getProc(nullptr, ride_info->mOwner));
            if (actor != nullptr)
                return isActorOnGroundContact(actor, true);
        }
    }

    if (mIsInAir & 1)
        return true;

    return isSwimming();
}

bool PlayerBase::isRagdollActiveMaybe() {
    if (getRagdollPhysicsConst()->mRagdollFlags & 0x40)
        return true;

    return getRagdollPhysicsConst()->mRagdollFlags2 & 0x2;
}

// NON_MATCHING: the original branches on the out-of-world timer test; ours materialises the
// comparison result directly.
bool PlayerBase::isOutOfWorldMaybe() {
    auto* damage_mgr = sead::DynamicCast<DamageMgrPlayer>(getDamageMgr());
    if (damage_mgr == nullptr)
        return false;

    if (damage_mgr->mOutOfWorldTimer <= 0.0f)
        return false;

    return true;
}

bool PlayerBase::isEquipChangeBlocked() {
    if (uking::event::eventMgrHasActiveEvent())
        return false;

    if (isSwimming())
        return true;

    if (isClimbing() && !(mStateFlags & 0x200))
        return true;

    if (mPlayerStateFlags & 0x2)
        return true;

    if (mStateFlags & 0x80002)
        return true;

    if (hasElementState(4))
        return true;

    return hasElementState(3);
}

// NON_MATCHING: the original branches to produce the final boolean; ours normalises the boolean
// result of the root AI check instead.
bool PlayerBase::isInHoldBlockingState() {
    if (uking::event::eventMgrHasActiveEvent())
        return false;

    if (isSwimming())
        return true;
    if (isClimbing())
        return true;
    if (mPlayerFlags4 & 0x2)
        return true;
    if (isOnLadder())
        return true;
    if (mPlayerStateFlags & 0x2)
        return true;
    if (mStateFlags & 0x80000)
        return true;
    if (isRidingHorse())
        return true;
    if (isShieldRide_())
        return true;
    if (isInAir())
        return true;
    if (mStateFlags & 0x80000008)
        return true;
    if (mPlayerFlags & 0x200000)
        return true;
    if (hasElementState(4))
        return true;
    if (hasElementState(3))
        return true;
    if (mPlayerFlags4 & 0x10000000)
        return true;

    if (mRootAi == nullptr)
        return false;

    if (!mRootAi->isCurrentAction("ドアを押して開ける"))
        return false;

    return true;
}

// NON_MATCHING: getEquipmentTypeName is not defined in this translation unit yet, so it is called
// instead of being inlined; the state flag byte test also loads the byte with sign extension.
bool PlayerBase::checkCanUseRuneCommon() {
    if (isInAir() && !(mPlayerFlags3Low & 0x8))
        return false;

    if (mStateFlags & 0x80000000)
        return false;
    if (mPlayerStateFlags2 & 0x2)
        return false;

    if (isDoingChargeAttack()) {
        if (!getASList()->invokeSequenceCallback(0x2d, nullptr, 0, 0,
                                                 &ksys::as::getASEventForFourthSlot, 0, true))
            return false;
    }

    if (mPlayerStateFlags & 0x2)
        return false;
    if (isRidingHorse())
        return false;
    if (isSwimming())
        return false;
    if (isClimbing())
        return false;
    if (isOnLadder())
        return false;
    if (mStateFlags & 0x80000)
        return false;
    if (mPlayerFlags4 & 0x2)
        return false;
    if (isParagliderOut())
        return false;
    if (mPlayerStateFlags & 0x80)
        return false;
    if (uking::event::eventMgrHasActiveEvent())
        return false;
    if (isUnequipping())
        return false;
    if (isItemOrBombStartASPlaying())
        return false;
    if (mPlayerStateFlags2 & 0x40)
        return false;
    if (mPlayerFlags4 & 0x4)
        return false;
    if (mPlayerFlags & 0x200000)
        return false;
    if (isSquatting() && mPlayerFlags6.isOnBit(9))
        return false;

    return mHeldItemTypeName == getEquipmentTypeName(0) ||
           mHeldItemTypeName == getEquipmentTypeName(6);
}

bool PlayerBase::checkCanUseMagnesis() {
    if (MagneMgr::instance()->isMagneGrabbing())
        return false;

    if (isShieldRide_())
        return false;

    return checkCanUseRuneCommon();
}

// NON_MATCHING: getEquipmentTypeName is not defined in this translation unit yet, so it is called
// instead of being inlined; the state flag byte test also loads the byte with sign extension.
bool PlayerBase::checkCanUseRemoteBomb() {
    RuneMgr* rune_mgr = RuneMgr::instance();

    if (rune_mgr->isSelectedRune(0)) {
        if (!rune_mgr->isRemoteBombAlive(0)) {
            if (mHeldItemTypeName != getEquipmentTypeName(0) &&
                mHeldItemTypeName != getEquipmentTypeName(7))
                return false;
        }
    } else if (rune_mgr->isSelectedRune(1)) {
        if (!rune_mgr->isRemoteBombAlive(1)) {
            if (mHeldItemTypeName != getEquipmentTypeName(0) &&
                mHeldItemTypeName != getEquipmentTypeName(7))
                return false;
        }
    }

    if (mStateFlags & 0x80001008)
        return false;
    if (mPlayerStateFlags2 & 0x2)
        return false;

    if (isDoingChargeAttack()) {
        if (!getASList()->invokeSequenceCallback(0x2d, nullptr, 0, 0,
                                                 &ksys::as::getASEventForFourthSlot, 0, true))
            return false;
    }

    if (mPlayerStateFlags & 0x2)
        return false;
    if (isRidingHorse())
        return false;
    if (isSwimming())
        return false;
    if (isClimbing())
        return false;
    if (isOnLadder())
        return false;
    if (mStateFlags & 0x80000)
        return false;
    if (mPlayerFlags4 & 0x2)
        return false;
    if (mPlayerStateFlags & 0x80)
        return false;
    if (uking::event::eventMgrHasActiveEvent())
        return false;
    if (isItemStartASPlaying())
        return false;

    if (mPlayerStateFlags2 & 0x40) {
        if (!getASList()->invokeSequenceCallback(2, nullptr, 0, 0,
                                                 &ksys::as::getASEventForFourthSlot, 0, true))
            return false;
    }

    return (mPlayerFlags4 & 0x4) == 0;
}

// NON_MATCHING: the state flag byte test loads the byte with sign extension instead of a plain
// byte load.
bool PlayerBase::checkCanUseCamera() {
    if (isInAir())
        return false;
    if (mStateFlags & 0x80000000)
        return false;
    if (mPlayerStateFlags16 & 0x202)
        return false;
    if (isRidingHorse())
        return false;
    if (isShieldRide_())
        return false;
    if (isSwimming())
        return false;
    if (isClimbing())
        return false;
    if (isOnLadder())
        return false;
    if (mStateFlags & 0x80000)
        return false;
    if (isParagliderOut())
        return false;
    if (mPlayerStateFlags & 0x80)
        return false;
    if (uking::event::eventMgrHasActiveEvent())
        return false;
    if (isPlayingItemEquipOrBombReadyAS())
        return false;
    if (mPlayerFlags4 & 0x4)
        return false;
    if (mPlayerFlags & 0x200000)
        return false;
    if (mStateFlags & 0x20)
        return false;

    if (isSquatting())
        return !mPlayerFlags6.isOnBit(9);

    return true;
}

bool PlayerBase::checkCanUseMotorcycle() {
    if (isShieldRide_())
        return false;

    return checkCanUseRuneCommon();
}

bool PlayerBase::checkCanUseAmiibo() {
    if (isShieldRide_())
        return false;

    return checkCanUseRuneCommon();
}

bool PlayerBase::getRiddenMotorcycleVec1178AndFlag(sead::Vector3f* out) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&PlayerInfo::instance()->getHorseLink(), &accessor))
        return false;

    if (!isMotorcycleFromAccess(&accessor))
        return false;

    return getMotorcycleVec1178AndFlagFromAccessMaybe(&accessor, out);
}

bool PlayerBase::getRiddenMotorcycleVec1178AndFlagViaIPlayer(sead::Vector3f* out) {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&PlayerInfo::instance()->getHorseLink(), &accessor))
        return false;

    if (!isMotorcycleFromAccess(&accessor))
        return false;

    return getMotorcycleVec1178AndFlagFromAccessMaybe(&accessor, out);
}

bool PlayerBase::isRidingHorse() {
    auto* ride_info = getRideInfo();
    if (!ride_info)
        return false;

    return ride_info->mRideState & 1;
}

// NON_MATCHING: the original is a member of the embedded IPlayer sub-object at +0xc38 and adjusts
// its self pointer to reach the PlayerBase; ours is a PlayerBase member.
bool PlayerBase::isRiding() {
    auto* ride_info = getRideInfo();
    if (!ride_info)
        return false;

    return ride_info->mRideState & 1;
}

bool PlayerBase::runeMgrCheckCanUseRoundBomb() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(0, this);
}

bool PlayerBase::runeMgrCheckCanUseSquareBomb() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(1, this);
}

bool PlayerBase::runeMgrCheckCanUseMagnesis() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(2, this);
}

bool PlayerBase::runeMgrCheckCanUseCryonis() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(4, this);
}

bool PlayerBase::runeMgrCheckCanUseCamera() {
    return RuneMgr::instance()->checkIsSelectedRuneAndCanUse(5, this);
}

bool PlayerBase::runeMgrCheckIsCameraSelected() const {
    RuneMgr* rune_mgr = RuneMgr::instance();
    if (!rune_mgr->isScopeActive())
        return false;

    return rune_mgr->isSelectedRune(5);
}

sead::Vector3f& PlayerBase::getPlayerPosForPostCalc() {
    return PlayerInfo::instance()->getPlayerPosForPostCalc();
}

sead::Vector3f& PlayerBase::getPlayerPosForPostCalcViaIPlayer() {
    return PlayerInfo::instance()->getPlayerPosForPostCalc();
}

void PlayerBase::setAwarenessSourceDisabled(bool disabled) {
    if (mAwarenessSourceHolder != nullptr)
        mAwarenessSourceHolder->mIsFrozen = disabled;
}

f32 PlayerBase::getChemicalIceRatio() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return 0.0f;

    return chemical->mIceRatio;
}

// NON_MATCHING: the original is a member of the embedded IPlayer sub-object at +0xc38 and adjusts
// its self pointer to reach the PlayerBase; ours is a PlayerBase member.
f32 PlayerBase::getChemicalIceRatioViaIPlayer() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return 0.0f;

    return chemical->mIceRatio;
}

s32 PlayerBase::getFireResistantLevel() {
    auto* chemical = getChemicalStuff();
    if (!chemical)
        return 0;

    return chemical->mFireResistLevel;
}

void PlayerBase::onMaxPositionExceeded(ksys::phys::RigidBody* body) {
    sead::Vector3f position;
    body->getPosition(&position);
}

void PlayerBase::requestAlphaMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, f32 alpha,
                                   f32 duration) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    player->mAlphaRequestLock.lock();
    player->mRequestedAlpha = alpha;

    if (duration == -1.0f) {
        if (player->getModelOpacity() < alpha)
            duration = cAlphaChangeDurationFast;
        else
            duration = cAlphaChangeDurationSlow;
    }

    player->mRequestedAlphaDuration = duration;
    player->mAlphaRequestDirty = true;
    player->mAlphaRequestLock.unlock();
}

PlayerBase* PlayerBase::getPlayerBaseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    return sead::DynamicCast<PlayerBase>(accessor.getActor());
}

void PlayerBase::setLinkedEnemyMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                     ksys::act::BaseProc* enemy) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    player->mLinkedEnemyLock.lock();
    player->mLinkedEnemyLink.acquire(enemy, false);
    player->mLinkedEnemyLock.unlock();
}

bool PlayerBase::reserveParashawlStart(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    player->mParashawlStartLock.lock();
    player->mParashawlStartReserved = true;
    player->mParashawlStartLock.unlock();
    return true;
}

void PlayerBase::requestJustAvoidMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                       bool slow_time_requested, void* token,
                                       ksys::act::BaseProc* attacker) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    player->mSlowTimeRequesterLock.lock();
    player->mSlowTimeRequested = slow_time_requested;
    player->mAttentionTargetLink.acquire(attacker, false);
    player->mSlowTimeRequesterName.copy(*static_cast<const sead::SafeString*>(token));
    player->mSlowTimeRequesterLock.unlock();
}

void PlayerBase::setExtraEnergy(const ksys::act::ActorLinkConstDataAccess& accessor, f32 energy) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    player->mItemStatusEffectLock.lock();
    player->mExtraEnergy = energy;
    player->mExtraEnergyTime = 0.0f;
    player->mItemStatusEffectLock.unlock();
}

void PlayerBase::setExtraLife(const ksys::act::ActorLinkConstDataAccess& accessor, f32 life) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    const s32 extra_life = static_cast<s32>(life);
    player->mItemStatusEffectLock.lock();
    player->mExtraLife = extra_life;
    player->mExtraLifeTime = 0.0f;
    player->mItemStatusEffectLock.unlock();
}

void PlayerBase::setMtx(const ksys::act::ActorLinkConstDataAccess& accessor,
                        const sead::Matrix34f& mtx) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return;

    player->mNewPlayerMtxLock.lock();
    player->mNewPlayerMtx = mtx;
    player->mStateLock.lock();
    player->mStateFlags2 |= 0x80;
    player->mStateLock.unlock();
    player->mNewPlayerMtxLock.unlock();
}

bool PlayerBase::clearStatusEffectsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    player->clearStatusEffects();
    return true;
}

bool PlayerBase::refillStaminaIfEventActiveMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    if (!uking::event::eventMgrHasActiveEvent())
        return false;

    PlayerInfo::instance()->setStaminaCurrentMax(PlayerInfo::instance()->getMaxStamina());
    return true;
}

bool PlayerBase::refillLifeIfEventActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;
    if (!uking::event::eventMgrHasActiveEvent())
        return false;

    PlayerInfo::instance()->setLifeForPlayerActor(
        PlayerInfo::instance()->getMaxLifeFromPlayerActor());
    return true;
}

bool PlayerBase::getAttachedTargetActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                        ksys::act::BaseProcAccessor* out) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(0, "getAttachedTargetActor");

    if (!out)
        return false;

    auto* ragdoll = player->getRagdollPhysicsConst();
    if (!ragdoll)
        return false;

    auto* climb = ragdoll->mClimbPhysics;
    if (!climb)
        return false;

    acquireActor(&climb->getAttachedActorLink(),
                 static_cast<ksys::act::ActorLinkConstDataAccess*>(out));
    return climb->getAttachedActorLink().hasProc();
}

bool PlayerBase::getLastDamageAttacker(const ksys::act::ActorLinkConstDataAccess& accessor,
                                       sead::BufferedSafeString* out) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(0, "getLastDamageAttacker");
    *out = player->mLastDamageAttackerName;
    return true;
}

bool PlayerBase::setRestartBuf(const ksys::act::ActorLinkConstDataAccess& accessor, void* pos,
                               f32 angle) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "setRestartBuf");

    player->mRestartBufLock.lock();
    player->mRestartBufPos = *static_cast<const sead::Vector3f*>(pos);
    player->mRestartBufAngle = angle;
    player->mRestartBufSet = true;
    player->mRestartBufLock.unlock();
    return true;
}

bool PlayerBase::isRidingThisSandSeal(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      ksys::act::Actor* actor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->mSandSealLink.hasProcById(actor);
}

bool PlayerBase::getSandSealActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                  ksys::act::BaseProcAccessor* out) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    if (!player->mSandSealLink.hasProcInCalcState())
        return false;

    return acquireActor(&player->mSandSealLink,
                        static_cast<ksys::act::ActorLinkConstDataAccess*>(out));
}

bool PlayerBase::isArmorSeriesInSlotMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                          u32 slot, void* series_type) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->isArmorSeriesInSlotMaybe(slot, series_type);
}

bool PlayerBase::isMainWeaponHitEnemy(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(2, "isMainWeaponHitEnemy");

    ksys::act::ActorLinkConstDataAccess weapon_accessor;
    auto* link = &player->getWeapons()->getProcLink(0);
    if (link->hasProc())
        acquireActor(link, &weapon_accessor);

    return Weapon::isHitEnemy(weapon_accessor);
}

const sead::Vector3f&
PlayerBase::getPosCopyMagnesis(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return sead::Vector3f::zero;

    return player->getAimBasePos();
}

const sead::Vector3f&
PlayerBase::getPosCopyMagnesis2(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return sead::Vector3f::zero;

    return player->getAimDir();
}

void PlayerBase::getMaskType(const ksys::act::ActorLinkConstDataAccess& accessor,
                             sead::SafeStringBase<char>* out) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player) {
        *out = sead::SafeStringBase<char>::cEmptyString;
        return;
    }

    player->getMaskType(out);
}

void PlayerBase::getArmorSeriesType(const ksys::act::ActorLinkConstDataAccess& accessor,
                                    sead::SafeStringBase<char>* out) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player) {
        *out = sead::SafeStringBase<char>::cEmptyString;
        return;
    }

    player->getArmorSeriesType(out);
}

void PlayerBase::getEnemyTeam(const ksys::act::ActorLinkConstDataAccess& accessor,
                              sead::SafeStringBase<char>* out) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player) {
        *out = sead::SafeStringBase<char>::cEmptyString;
        return;
    }

    player->getEnemyTeamMaybe(out);
}

bool PlayerBase::isFullArmorSeriesSetMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->isFullArmorSeriesSet();
}

bool PlayerBase::isEquipedDyedArmor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->isEquippedDyedArmor();
}

s32 PlayerBase::getNumEquippedDyeableArmorsMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0;

    return player->getNumEquippedDyeableArmors();
}

bool PlayerBase::isAnyArmorSlotEmpty(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->isAnyArmorSlotEmpty();
}

bool PlayerBase::isFireHeroActive(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->isFireHeroActive();
}

bool PlayerBase::isRideJumpingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->mPlayerFlags3 >> 31;
}

bool PlayerBase::isGettingOffHorseMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return (player->mStateFlags >> 21) & 1;
}

bool PlayerBase::isGuidedMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return (player->mStateFlags >> 22) & 1;
}

bool PlayerBase::isHorseGetOffPastThresholdMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return (player->mStateFlags >> 23) & 1;
}

// NON_MATCHING: only codegen differences -- the original loads the flag byte unsigned and
// tests its top bit, ours widens the byte with sign extension and tests its sign.
bool PlayerBase::isShieldOrBoardSurfingMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return (player->mPlayerStateFlags >> 7) & 1;
}

bool PlayerBase::isClimbingStep(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    auto* root_ai = player->mRootAi;
    if (!root_ai)
        return false;

    return root_ai->isCurrentAction("段差登り");
}

bool PlayerBase::isCameraChaseBlocked(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->isCameraChaseBlocked();
}

bool PlayerBase::isDiveMoveActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return player->isDiveMoveActive();
}

bool PlayerBase::isSubjectViewActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return (player->mPlayerStateFlags >> 3) & 1;
}

bool PlayerBase::isRuneScopeActive(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return RuneMgr::instance()->isTelescopeActive();
}

bool PlayerBase::hasFallenOutOfWorld(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    return (player->mPlayerFlags2 >> 19) & 1;
}

f32 PlayerBase::getStopTimerReloadTime(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;

    return player->getParam()->getRes().mGParamList->getPlayer()->mStopTimerReloadTime.ref();
}

f32 PlayerBase::getStopTimerBlowAngle(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;

    return player->getParam()->getRes().mGParamList->getPlayer()->mStopTimerBlowAngle.ref();
}

f32 PlayerBase::getStopTimerBlowSpeedLimit(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 0.0f;

    return player->getParam()->getRes().mGParamList->getPlayer()->mStopTimerBlowSpeedLimit.ref();
}

s32 PlayerBase::getStopTimerImpulseMaxCountSmallSword(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1;

    return player->getParam()
        ->getRes()
        .mGParamList->getPlayer()
        ->mStopTimerImpluseMaxCountSmallSword.ref();
}

s32 PlayerBase::getStopTimerImpulseMaxCountLargeSword(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1;

    return player->getParam()
        ->getRes()
        .mGParamList->getPlayer()
        ->mStopTimerImpluseMaxCountLargeSword.ref();
}

s32 PlayerBase::getStopTimerImpulseMaxCountSpear(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1;

    return player->getParam()
        ->getRes()
        .mGParamList->getPlayer()
        ->mStopTimerImpluseMaxCountSpear.ref();
}

f32 PlayerBase::getAncientAttackRate(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return 1.0f;

    return player->getAncientAttackRate();
}

bool PlayerBase::checkAttachedTargetActorFlagsMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    if (player->getRagdollPhysicsConst()->mRagdollFlags & 0x40)
        return true;

    return player->getRagdollPhysicsConst()->mRagdollFlags2 & 0x2;
}

bool PlayerBase::setPlayerStateToUnequipAndWait(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(0, "method");
    player->setPlayerStateToUnequipAndWait();
    return true;
}

bool PlayerBase::isNoStandSquat(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(0, "isNoStandSquat");
    return player->mPlayerFlags6.isOnBit(9);
}

bool PlayerBase::forbidComebackMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "method");
    player->mStateLock.lock();
    player->mStateFlags2 |= 0x8;
    player->mStateLock.unlock();
    return true;
}

bool PlayerBase::setGuardianTargetingPlayerMaybe(
    const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "method");
    player->mStateLock.lock();
    player->mStateFlags2 |= 0x20;
    player->mStateLock.unlock();
    return true;
}

bool PlayerBase::isBgCrossFoot(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "isBgCrossFoot");
    return player->mIsInAir & 0x1;
}

bool PlayerBase::isBgCrossSlideFoot(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "isBgCrossSlideFoot");
    return player->mIsInAir & 0x4;
}

bool PlayerBase::isGroundForEvent(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "isGroundForEvent");
    return player->isGroundForEvent();
}

// NON_MATCHING: only codegen differences -- the original loads the flag byte unsigned and
// tests its top bit, ours widens the byte with sign extension and tests its sign.
bool PlayerBase::isHitRoof(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "isHitRoof");
    return player->mIsInAir >> 7;
}

// NON_MATCHING: only codegen differences -- the original loads the flag byte unsigned and
// tests its top bit, ours widens the byte with sign extension and tests its sign.
bool PlayerBase::isShieldRideOnGround(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "isShieldRideOnGround");

    if (!(player->mPlayerStateFlags & 0x80))
        return false;
    if (player->mStateFlags & 0x20000)
        return false;

    return player->mIsInAir & 0x1;
}

bool PlayerBase::isNoShieldDamageFloor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* player = getPlayerBaseMaybe(accessor);
    if (!player)
        return false;

    accessor.debugLog(1, "isNoShieldDamageFloor");
    return player->isNoShieldDamageFloor();
}

}  // namespace uking::act
