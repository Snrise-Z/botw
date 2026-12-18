#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <thread/seadReadWriteLock.h>
#include "Game/Actor/Damage/actDamageReactionTable.h"
#include "Game/Actor/Damage/actMasterSwordEvilSourceList.h"
#include "Game/Actor/Damage/actRegisteredEnemyList.h"
#include "Game/Actor/Damage/actWizzrobeWeatherRequest.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Returns the rank (strength) of the enemy tracked by `link`.
s32 getEnemyRank(const ksys::act::BaseProcLink* link);

/// An actor that is in the enemy notice limit list.
struct EnemyNoticeInfo {
    /* 0x00 */ ksys::act::BaseProcLink mLink;
    /// Distance to the actor, used to decide which entries are kept when the list is trimmed.
    /* 0x10 */ f32 mDistance;
    /// Grants the entry a 10 unit distance bonus when the list is trimmed.
    /* 0x14 */ bool mHasDistanceBonus;
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeInfo, 0x18);

/// The list of enemies that are being noticed, together with the interval during which enemies
/// are not allowed to start an attack.
struct EnemyNoticeLimitList {
    /// The actors that are in the list, ordered by distance.
    /* 0x00 */ EnemyNoticeInfo mEntries[8];
    /// The remaining time before enemies may start an attack again.
    /* 0xc0 */ ksys::Timer mAttackPermitInterval;
};
KSYS_CHECK_SIZE_NX150(EnemyNoticeLimitList, 0xd0);

/// Returns whether the interval during which enemies are not allowed to start an attack is over.
bool isEnemyAttackPermitIntervalOver(EnemyNoticeLimitList* list, ksys::act::Actor* actor);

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
    bool isOneHitObliteratorActive() const { return mOneHitObliteratorActive; }

    RegisteredEnemyList& getRegisteredEnemyList() { return mRegisteredEnemyList; }
    const RegisteredEnemyList& getRegisteredEnemyList() const { return mRegisteredEnemyList; }

    WizzrobeWeatherRequest& getWizzrobeWeatherRequest() { return mWizzrobeWeatherRequest; }
    const WizzrobeWeatherRequest& getWizzrobeWeatherRequest() const {
        return mWizzrobeWeatherRequest;
    }

    MasterSwordEvilSourceList& getMasterSwordEvilSourceList() { return mMasterSwordEvilSourceList; }

    EnemyNoticeLimitList& getEnemyNoticeLimitList() { return mEnemyNoticeLimitList; }
    const EnemyNoticeLimitList& getEnemyNoticeLimitList() const { return mEnemyNoticeLimitList; }

private:
    /* 0x0028 */ u8 TEMP_28[0x4f8 - 0x28];
    /* 0x04f8 */ EnemyNoticeLimitList mEnemyNoticeLimitList;
    /* 0x05c8 */ u8 TEMP_5c8[0x08];
    /* 0x05d0 */ DamageReactionTable mReactionTable;
    /* 0x0630 */ u8 TEMP_630[0x790 - 0x630];
    /* 0x0790 */ WizzrobeWeatherRequest mWizzrobeWeatherRequest;
    /* 0x0868 */ u8 TEMP_868[0xb90 - 0x868];
    /* 0x0b90 */ MasterSwordEvilSourceList mMasterSwordEvilSourceList;
    /* 0x0cd8 */ u8 TEMP_cd8[0xce0 - 0xcd8];
    /* 0x0ce0 */ RegisteredEnemyList mRegisteredEnemyList;
    /* 0x0d00 */ sead::ReadWriteLock mLock;
    /* 0x0db8 */ u8 TEMP_db8[0x11e4 - 0xdb8];
    /* 0x11e4 */ f32 mMasterSwordSearchEvilDist;
    /* 0x11e8 */ bool mMasterSwordDetectedEvil;
    /* 0x11e9 */ bool mMasterSwordDisableTrueForm;
    /* 0x11ea */ bool mOneHitObliteratorActive;
    /* 0x11f0 */ ksys::act::BaseProcLink _11f0;
    /* 0x1200 */ ksys::act::BaseProcLink _1200;
    /* 0x1210 */ ksys::act::BaseProcLink _1210;
    /* 0x1220 */ ksys::act::BaseProcLink _1230;
    /* 0x1230 */ sead::ReadWriteLock mProcLinkLock;
    /* 0x12e8 */ void* _12e8;
};
KSYS_CHECK_SIZE_NX150(DamageInfoMgr, 0x12F0);

/// Returns the number of frames the shield has to stay airborne while surfing before landing
/// counts as a surf hit.
s32 getShieldRideAirFrame();

}  // namespace uking::act
