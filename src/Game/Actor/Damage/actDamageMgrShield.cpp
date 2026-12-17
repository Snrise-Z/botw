#include "Game/Actor/Damage/actDamageMgrShield.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectShield.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

DamageMgrShield::DamageMgrShield(ksys::act::Actor* actor) : DamageMgrWeapon(actor) {
    mSurfTimer = 0.0f;
    mSurfAirTimer = 0.0f;
    mLifeDamage = WeaponModifierInfo::getLifeMultiplier();
    mShieldDamageApplied = false;
}

DamageMgrShield::~DamageMgrShield() = default;

void DamageMgrShield::setLifeDamage(f32 damage) {
    mLifeDamage =
        static_cast<s32>(static_cast<f32>(WeaponModifierInfo::getLifeMultiplier()) * damage);
}

s32 DamageMgrShield::getLifeDamage() {
    return mLifeDamage;
}

bool DamageMgrShield::isShieldDamageApplied() {
    return mShieldDamageApplied;
}

s32 DamageMgrShield::getNumCallbacks() {
    return 1;
}

void DamageMgrShield::resetDamage() {
    DamageManagerBase::resetDamage();
    resetDamageInfo();
    mSurfTimer = 0.0f;
    mSurfAirTimer = 0.0f;
    mShieldDamageApplied = false;
}

bool DamageMgrShield::shieldSurfDamageLogic(s32* damage, s32* df48, s32* minDmg, s32* f50, s32* f54,
                                            s32* f40) {
    auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(mActor);
    if (!weapon || !weapon->isParentPlayer())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&weapon->mParentLink, &accessor);

    if (!PlayerBase::isShieldRideOnGround(accessor)) {
        ksys::Timer::update(&mSurfAirTimer, 1.0f);
        return false;
    }

    const f32 ride_break_ratio =
        weapon->getParam()->getRes().mGParamList->getShield()->mRideBreakRatio.ref();

    s32 surf_damage;
    if (mSurfAirTimer > static_cast<f32>(get10())) {
        const s32 life_damage = mLifeDamage;
        mSurfAirTimer = 0.0f;
        surf_damage = static_cast<s32>(
            ride_break_ratio *
            static_cast<f32>(DamageInfoMgr::getShieldRideHitBaseDamage() * life_damage));
    } else {
        surf_damage = 0;
    }

    if (PlayerBase::isNoShieldDamageFloor(accessor))
        return false;

    const sead::Vector3f& velocity = ksys::act::acc::getVelocity(accessor);
    const f32 speed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.y * velocity.y +
                                        velocity.z * velocity.z);
    if (speed > 0.03f) {
        const s32 base_frame = DamageInfoMgr::getShieldRideBaseFrame();
        if (base_frame == 0)
            return false;

        ksys::Timer::update(&mSurfTimer, ride_break_ratio);
        if (mSurfTimer > static_cast<f32>(base_frame)) {
            const s32 count = static_cast<s32>(mSurfTimer / static_cast<f32>(base_frame));
            mSurfTimer -= static_cast<f32>(base_frame);
            if (count >= 1) {
                surf_damage += mLifeDamage * count;
                *damage = surf_damage;
                *df48 = 0;
                *minDmg = 0;
                *f50 = 5;
                *f54 = 0xf;
                *f40 = 1;
                return true;
            }
        }
    }

    if (surf_damage < 1)
        return false;

    *damage = surf_damage;
    *df48 = 0;
    *minDmg = 0;
    *f50 = 5;
    *f54 = 0xf;
    *f40 = 1;
    return true;
}

bool DamageMgrShield::shieldDamageLogic(s32* damage, s32* df48, s32* minDmg, s32* f50, s32* f54,
                                        s32* f40) {
    auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(mActor);
    if (!weapon || !weapon->isParentPlayer())
        return false;

    if (!hasAttackInfo(weapon))
        return false;

    AttackInfo* info = getAttackInfo(weapon, 0);
    if (!info)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&info->mProcLink, &accessor);

    if (!checkActorDamageFlag16AtLevel(accessor, 0) && !(info->mFlags & 1))
        return false;

    if (ksys::act::hasTag(&info->mProcLink, 0x51e73965))
        return false;

    *damage = mLifeDamage;
    *df48 = 0;
    *minDmg = 0;
    *f50 = 5;
    *f54 = 0xf;
    *f40 = 1;
    return true;
}

void DamageMgrShield::calcDamage() {
    u32 player_damage = 0;
    u32 player_df48 = 0;
    u32 player_f50 = 0xffffffff;
    u32 player_f54 = 0xffffffff;
    u32 player_minDmg = 0;
    if (mIsOwnedByPlayer)
        handleDamageForPlayer(&player_damage, &player_df48, &player_minDmg, &player_f50,
                              &player_f54);

    mShieldDamageApplied = false;
    resetDamageInfo();

    s32 damage = 0;
    s32 df48 = 0;
    s32 minDmg = 0;
    s32 f54 = -1;
    s32 f50 = -1;
    s32 f40 = 0;

    if (mDisableDamageCalc != 0)
        return;

    if (mIsOwnedByPlayer && shieldSurfDamageLogic(&damage, &df48, &minDmg, &f50, &f54, &f40) &&
        addDamage(2, damage, df48, minDmg, f50, f54, f40)) {
        mDamageCause = 2;
    }

    if (shieldDamageLogic(&damage, &df48, &minDmg, &f50, &f54, &f40) &&
        addDamage(3, damage, df48, minDmg, f50, f54, f40)) {
        mDamageCause = 3;
    }

    auto* chemical = mActor->getChemicalStuff();
    if (chemical && chemical->mElementState == 3) {
        s32* life = mActor->getLife();
        damage = life ? *life : 1;
        df48 = 0;
        minDmg = 0;
        f50 = 9;
        f54 = 0x1e;
        f40 = 1;
        if (addDamage(1, damage, df48, minDmg, f50, f54, f40))
            mDamageCause = 1;
    }

    if (addDamage(4, player_damage, player_df48, player_minDmg, player_f50, player_f54, 1)) {
        mShieldDamageApplied = true;
        mDamageCause = 4;
    }

    callDamageCallbacks(0, reinterpret_cast<u32*>(&mDamage), &mImpulse,
                        reinterpret_cast<u32*>(&mMinDmg), reinterpret_cast<u32*>(&mReactionType),
                        reinterpret_cast<u32*>(&mDamageType), 0);
}

}  // namespace uking::act
