#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <thread/seadReadWriteLock.h>
#include "Game/Actor/Damage/actDamageReactionTable.h"
#include "Game/Actor/Damage/actEnemyNoticeLimitList.h"
#include "Game/Actor/Damage/actMasterSwordEvilSourceList.h"
#include "Game/Actor/Damage/actRegisteredEnemyList.h"
#include "Game/Actor/Damage/actWeaponLinkTimers.h"
#include "Game/Actor/Damage/actWizzrobeWeatherRequest.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Returns the rank (strength) of the enemy tracked by `link`.
s32 getEnemyRank(const ksys::act::BaseProcLink* link);

/// Returns the global flag at 0x710243c398. Weapon::doAttackMaybe uses it to decide whether the
/// weapon's element effect is enabled, and Weapon::onReleased uses it to decide whether the
/// equipped weapon's item value is updated.
/// The body (0x710067477c) has not been decompiled yet; only its signature is known.
bool isEquippedWeaponDataUpdateActiveMaybe();

/// Four links to the actors that are tracked as the nearest ones to the player, and the index of
/// the nearest of them. All accesses are protected by a read-write lock.
class DamageInfoProcLinks4 {
public:
    /// Stores @a proc in the first slot that is not in use.
    /// @return whether a slot was free.
    bool acquireFreeSlot(ksys::act::BaseProc* proc);
    /// Clears the slot that refers to @a proc.
    void releaseActor(ksys::act::BaseProc* actor);
    /// Returns whether the nearest actor of the four is the player.
    bool isNearestLinkedActorToPlayer() const;

    // 0x00
    ksys::act::BaseProcLink mLinks[4];
    // 0x40
    sead::ReadWriteLock mLock;
    /// Index of the nearest of the four actors, or -1 if there is none.
    // 0xf8
    s32 mNearestIdx{-1};
    // 0xfc
    u8 _fc[4];
};
KSYS_CHECK_SIZE_NX150(DamageInfoProcLinks4, 0x100);

// FIXME: incomplete
class DamageInfoMgr {
    SEAD_SINGLETON_DISPOSER(DamageInfoMgr)
    DamageInfoMgr();
    virtual ~DamageInfoMgr();

public:
    void init(sead::Heap* heap);

    /// Boomerang remote bombs are a scrapped feature.
    static bool enableBoomerangRemoteBombs();
    static int getShieldRideBaseFrame();
    static int getShieldRideHitBaseDamage();
    static f32 getCriticalAttackRatio();

    bool isTrueFormMasterSword() const;

    sead::Buffer<DamageReactionTable::Reaction>& getDamagesArray() {
        return mReactionTable.mBuffer;
    }
    const sead::Buffer<DamageReactionTable::Reaction>& getDamagesArray() const {
        return mReactionTable.mBuffer;
    }

    DamageReactionTable& getReactionTable() { return mReactionTable; }
    const DamageReactionTable& getReactionTable() const { return mReactionTable; }
    f32 getMasterSwordSearchEvilDist() const { return mMasterSwordSearchEvilDist; }
    bool isMasterSwordDetectedEvil() const { return mMasterSwordDetectedEvil; }
    bool isMasterSwordDisableTrueForm() const { return mMasterSwordDisableTrueForm; }
    void setMasterSwordDisableTrueForm(bool disable) { mMasterSwordDisableTrueForm = disable; }
    bool isOneHitObliteratorActive() const { return mOneHitObliteratorActive; }

    RegisteredEnemyList& getRegisteredEnemyList() { return mRegisteredEnemyList; }
    const RegisteredEnemyList& getRegisteredEnemyList() const { return mRegisteredEnemyList; }

    WizzrobeWeatherRequest& getWizzrobeWeatherRequest() { return mWizzrobeWeatherRequest; }
    const WizzrobeWeatherRequest& getWizzrobeWeatherRequest() const {
        return mWizzrobeWeatherRequest;
    }

    MasterSwordEvilSourceList& getMasterSwordEvilSourceList() { return mMasterSwordEvilSourceList; }

    DamageInfoProcLinks4& getProcLinks() { return mProcLinks; }
    const DamageInfoProcLinks4& getProcLinks() const { return mProcLinks; }

    EnemyNoticeLimitList& getEnemyNoticeLimitList() { return mEnemyNoticeLimitList; }
    const EnemyNoticeLimitList& getEnemyNoticeLimitList() const { return mEnemyNoticeLimitList; }

private:
    /* 0x0028 */ u8 TEMP_8[0x4f8 - 0x28];
    /* 0x04f8 */ EnemyNoticeLimitList mEnemyNoticeLimitList;
    /* 0x05d0 */ DamageReactionTable mReactionTable;
    /* 0x0630 */ u8 TEMP_630[0x790 - 0x630];
    /* 0x0790 */ WizzrobeWeatherRequest mWizzrobeWeatherRequest;
    /* 0x0868 */ WeaponLinkTimers mWeaponLinkTimers;
    /* 0x0b90 */ MasterSwordEvilSourceList mMasterSwordEvilSourceList;
    /* 0x0cd8 */ u8 TEMP_cd8[0xce0 - 0xcd8];
    /* 0x0ce0 */ RegisteredEnemyList mRegisteredEnemyList;
    /* 0x0d00 */ sead::ReadWriteLock mLock;
    /* 0x0db8 */ u8 TEMP_db8[0x11e4 - 0xdb8];
    /* 0x11e4 */ f32 mMasterSwordSearchEvilDist;
    /* 0x11e8 */ bool mMasterSwordDetectedEvil;
    /* 0x11e9 */ bool mMasterSwordDisableTrueForm;
    /* 0x11ea */ bool mOneHitObliteratorActive;
    /* 0x11f0 */ DamageInfoProcLinks4 mProcLinks;
};
KSYS_CHECK_SIZE_NX150(DamageInfoMgr, 0x12F0);

/// Returns the number of frames the shield has to stay airborne while surfing before landing
/// counts as a surf hit.
s32 getShieldRideAirFrame();

}  // namespace uking::act
