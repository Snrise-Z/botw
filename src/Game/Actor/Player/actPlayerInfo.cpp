#include "Game/Actor/Player/actPlayerInfo.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/ksys.h"

namespace uking::act {

SEAD_SINGLETON_DISPOSER_IMPL(PlayerInfo)

PlayerInfo::PlayerInfo() = default;
PlayerInfo::~PlayerInfo() = default;

bool PlayerInfo::init() {
    return true;
}

ksys::act::BaseProcLink& PlayerInfo::getSomeProcLink() {
    if (sInstance)
        return sInstance->mPlayerLink;
    return ksys::act::getDummyBaseProcLink();
}

bool PlayerInfo::getPlayerMaybe(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!sInstance)
        return false;
    ksys::act::acquireActor(&sInstance->mPlayerLink, accessor);
    return accessor->hasProc();
}

void PlayerInfo::setPlayerActor(PlayerBase* player) {
    if (mPlayerActor)
        return;

    ksys::act::PlayerLink* player_link = nullptr;
    if (player)
        player_link = &player->mPlayerLink;

    mPlayerActor = player;
    ksys::setPlayerLink(player_link);
    mPlayerLink.acquire(player, false);
}

void PlayerInfo::resetPlayer(PlayerBase* player) {
    if (mPlayerActor == player) {
        mPlayerActor = nullptr;
        ksys::setPlayerLink(nullptr);
    }
}

bool PlayerInfo::acquireHorse(ksys::act::BaseProc* horse) {
    return mHorseLink.acquire(horse, false);
}

void PlayerInfo::setHorseLink(const ksys::act::BaseProcLink& horse_link) {
    mHorseLink = horse_link;
}

PlayerBase* PlayerInfo::getPlayer() const {
    if (!mPlayerActor) {
        return nullptr;
    }
    ksys::act::BaseProcMgr::instance()->isAccessingProcSafe(mPlayerActor, nullptr);
    return mPlayerActor;
}

PlayerBase* PlayerInfo::getPlayer_() const {
    if (!mPlayerActor) {
        return nullptr;
    }
    ksys::act::BaseProcMgr::instance()->isAccessingProcSafe(mPlayerActor, nullptr);
    return mPlayerActor;
}

ksys::act::Actor* PlayerInfo::getRiddenHorse() const {
    PlayerBase* player = getPlayer();
    if (!player)
        return nullptr;
    if (!player->isRidingHorse())
        return nullptr;

    auto* proc = mHorseLink.getProc(nullptr, nullptr);
    return sead::DynamicCast<ksys::act::Actor>(proc);
}

s32 PlayerInfo::getMaxLifeFromPlayerActor() const {
    return mPlayerActor ? mPlayerActor->getMaxLife() : 0;
}

void PlayerInfo::setMaxLifeForPlayerActor(s32 max_heart) {
    if (mPlayerActor)
        mPlayerActor->mMaxLife = max_heart;
}

void PlayerInfo::setMaxHeartValue(s32 quarter_hearts) {
    ksys::gdt::setFlag_MaxHartValue(quarter_hearts);
    mMaxHeartValue = static_cast<f32>(quarter_hearts);
}

u32 PlayerInfo::getMaxHeartValue() const {
    // Return type is unsigned, but the conversion is signed
    return static_cast<s32>(mMaxHeartValue);
}

void PlayerInfo::updateMaxHeartValueFromGameData() {
    mMaxHeartValue = static_cast<f32>(ksys::gdt::getFlag_MaxHartValue());
}

void PlayerInfo::setLifeForPlayerActor(s32 life) {
    if (mPlayerActor) {
        *mPlayerActor->getLife() = life;
    }
}

s32 PlayerInfo::getLifeFromPlayerActor() const {
    if (!mPlayerActor) {
        return 0;
    }
    auto* life = mPlayerActor->getLife();
    return life ? *life : 1;
}

void PlayerInfo::updateCurrentHartFlagFromPlayerActor() {
    s32 hart = getLifeFromPlayerActor();
    if (hart > getMaxLifeFromPlayerActor()) {
        hart = getMaxLifeFromPlayerActor();
        setLifeForPlayerActor(hart);
    }

    ksys::gdt::setFlag_CurrentHart(hart, false);
}

// NON_MATCHING: the restart flag and the max heart value are assigned to different registers; the
// instruction sequence is otherwise identical.
void PlayerInfo::updateLifeAfterGameOver() {
    s32 hart = ksys::gdt::getFlag_CurrentHart(false);
    s32 max_hart = sead::Mathi::max(hart, 12);
    hart = sIsRestartStageFromGameOver ? max_hart : hart;

    setLifeForPlayerActor(hart ? hart : 1);
}

void PlayerInfo::resetLifeToBeforeSwordPull() {
    if (!mPlayerActor)
        return;

    auto* life = mPlayerActor->getLife();
    s32 before = life ? *life : 1;
    if (before != mPlayerActor->getMaxLife())
        ui::startHeartGaugeLifeUpDemo();

    if (mExtraLifeBeforeSwordPull != 0.0f) {
        mPlayerActor->setExtraLife(static_cast<s32>(mExtraLifeBeforeSwordPull), 0.0f);
        mPlayerActor->clearStatusEffects();
    }

    setLifeForPlayerActor(static_cast<s32>(mLifeBeforeSwordPull));
}

void PlayerInfo::saveLifeInfoForSwordPull() {
    if (!mPlayerActor)
        return;

    mLifeBeforeSwordPull = static_cast<f32>(getLifeFromPlayerActor());
    mExtraLifeBeforeSwordPull = static_cast<f32>(mPlayerActor->getExtraLife());
}

void PlayerInfo::recoverLife() {
    setLifeForPlayerActor(getMaxLifeFromPlayerActor());
}

void PlayerInfo::setStaminaCurrentMax(f32 max_stamina) {
    ksys::gdt::setFlag_StaminaCurrentMax(max_stamina);
    mStaminaCurrentMax = max_stamina;
}

f32 PlayerInfo::getStaminaCurrentMax() const {
    return mStaminaCurrentMax;
}

void PlayerInfo::updateStaminaCurrentMaxFromGameData() {
    mStaminaCurrentMax = ksys::gdt::getFlag_StaminaCurrentMax();
}

void PlayerInfo::setStaminaMax(f32 max_stamina) {
    ksys::gdt::setFlag_StaminaMax(max_stamina);
    mStaminaMax = max_stamina;
}

f32 PlayerInfo::getStaminaMax() const {
    return mStaminaMax;
}

void PlayerInfo::updateStaminaMaxFromGameData() {
    mStaminaMax = ksys::gdt::getFlag_StaminaMax();
}

void PlayerInfo::setMaxStaminaForPlayerActor(f32 max_stamina) {
    if (mPlayerActor)
        mPlayerActor->mMaxStamina = max_stamina;
}

f32 PlayerInfo::getMaxStamina() const {
    return mPlayerActor ? mPlayerActor->mMaxStamina : 0.0f;
}

void PlayerInfo::recoverStamina() {
    setStaminaCurrentMax(getMaxStamina());
}

void PlayerInfo::recoverCondition() {
    PlayerBase* player = mPlayerActor;
    if (!player)
        return;

    player->mEquipChangeLock.lock();
    player->mFlags |= 0x100;
    player->mEquipChangeLock.unlock();
}

PlayerBase* PlayerInfo::getPlayerUnchecked() {
    return mPlayerActor;
}

sead::Vector3f& PlayerInfo::getPlayerPos() {
    ksys::act::ActorLinkConstDataAccess accessor;

    ksys::act::acquireActor(&mPlayerLink, &accessor);
    accessor.debugLog(1, "getPlayerPos");
    return mPlayerPos;
}

sead::Vector3f& PlayerInfo::getPlayerPosForPostCalc() {
    ksys::act::ActorLinkConstDataAccess accessor;

    ksys::act::acquireActor(&mPlayerLink, &accessor);
    accessor.debugLog(0, "getPlayerPosForPostCalc");
    return mPlayerPosForPostCalc;
}

sead::Vector3f& PlayerInfo::getPlayerPosCopy8() {
    if (mPlayerActor)
        return mPlayerActor->getPosCopy8();
    return const_cast<sead::Vector3f&>(sead::Vector3f::zero);
}

}  // namespace uking::act
