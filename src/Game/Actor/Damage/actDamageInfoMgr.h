#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadDisposer.h>
#include <thread/seadReadWriteLock.h>
#include "Game/Actor/Damage/actDamageReactionTable.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

class RegisteredEnemy;

/// The list of enemies that are registered for the battle state, protected by a spin lock.
/// FIXME: incomplete. Only the fields used by damage/battle code have been modelled.
struct RegisteredEnemyList {
    /* 0x00 */ s32 mSize;
    /* 0x08 */ RegisteredEnemy* mBuffer;
    /* 0x10 */ s32 mCapacity;
    /* 0x14 */ bool mAnyEnemyRegistered;
    /* 0x18 */ SpinLock mLock;
};
KSYS_CHECK_SIZE_NX150(RegisteredEnemyList, 0x20);

/// Returns the rank (strength) of the enemy tracked by `link`.
s32 getEnemyRank(const ksys::act::BaseProcLink* link);

/// Counts the registered enemies near the player whose flag 2 bit 25 is set.
s32 countRegisteredEnemiesWithFlags2Bit25NearPlayer(const RegisteredEnemyList* list, f32 distance);

// FIXME: incomplete
class DamageInfoMgr {
    SEAD_SINGLETON_DISPOSER(DamageInfoMgr)
    DamageInfoMgr();
    virtual ~DamageInfoMgr();

public:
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
    f32 getMasterSwordSearchEvilDist() const { return mMasterSwordSearchEvilDist; }
    bool isMasterSwordDetectedEvil() const { return mMasterSwordDetectedEvil; }
    bool isMasterSwordDisableTrueForm() const { return mMasterSwordDisableTrueForm; }
    bool isOneHitObliteratorActive() const { return mOneHitObliteratorActive; }

    RegisteredEnemyList& getRegisteredEnemyList() { return mRegisteredEnemyList; }
    const RegisteredEnemyList& getRegisteredEnemyList() const { return mRegisteredEnemyList; }

private:
    /* 0x0028 */ u8 TEMP_8[0x5d0 - 0x28];
    /* 0x05d0 */ DamageReactionTable mReactionTable;
    /* 0x0630 */ u8 TEMP_630[0xce0 - 0x630];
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

}  // namespace uking::act
