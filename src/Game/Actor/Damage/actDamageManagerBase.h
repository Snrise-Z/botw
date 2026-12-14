#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <heap/seadExpHeap.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace ksys {
class Message;
}  // namespace ksys

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class ActorParam;
}  // namespace ksys::act

namespace uking::act {

class DamageManagerBase;

/// FIXME: name. Checks whether the actor's current damage reaction is one of the reactions that
/// make it retreat (1, 2 or 5).
bool isBlownOffDamageType(ksys::act::Actor* actor);

/// Returns whether @a damageType is one of the damage types caused by falling.
bool isFallDamageType(s32 damageType);

/// Returns the derived damage manager of @a actor, or nullptr if the actor has none.
DamageManagerBase* getDamageMgrDerived(ksys::act::Actor* actor);

// FIXME: Unknown base 2. Helper functions maybe? Might also contain some of the fields from
// DamageManagerBase.
class DamageManagerBase_UnknownBase2 {
public:
    virtual ~DamageManagerBase_UnknownBase2() = default;
};

class DamageManagerBase : public ksys::act::IDamageManager, public DamageManagerBase_UnknownBase2 {
public:
    explicit DamageManagerBase(ksys::act::Actor* actor);
    ~DamageManagerBase() override = default;

    SEAD_RTTI_OVERRIDE(DamageManagerBase, ksys::act::IDamageManager)

    u32 getDamage() override;
    s32 getField48() override { return mField_48; }
    s32 getMinDmg() override { return mMinDmg; }
    s32 getField50() override { return mField_50; }
    s32 getField54() override { return mField_54; }
    bool checkDamageFlags(s32 damage_flag) override { return false; }
    s32 getFlags2() override { return mFlags2; }
    virtual f32 getStasisBlowPowerRatio() { return 0.0f; }
    virtual bool getStasisBlowVelocity(sead::Vector3f* velocity) { return false; }
    virtual bool applyDamage(s32& life);
    virtual bool handleMessage(const ksys::Message&) { return false; }
    virtual void accumulateStasisBlowVelocity() {}
    virtual s32 getNumCallbacks();
    virtual bool initCallbacks(sead::Heap* heap);

    virtual void resetDamage();

    virtual void preDelete2() {}
    virtual void calcDamage() {}
    virtual bool allocStruct20(sead::Heap* heap);
    virtual void preDelete1();
    virtual s64 m25() { return 0; }
    virtual s64 m26() { return 0; }
    virtual s32 getPosition() { return 0; }
    virtual bool getDamageDir(sead::Vector3f* dir) { return false; }

    /// Writes the normalized damage direction to @a dir. Falls back to getDamageDir() when there
    /// is no attacker to compute a direction from.
    virtual bool getDamageDirNormalized(sead::Vector3f* dir);

    /// Writes the direction the damage came from to @a dir.
    virtual bool getDamageDirection(sead::Vector3f* dir);

    virtual bool getHitDirection(sead::Vector3f* dir) { return false; }
    virtual s32 getDamageImpulse() { return 0; }
    virtual s64 getAttackOtherMaterialMask() { return 0; }
    virtual s64 tgSensorMaterialOnHitMaybe() { return 0; }
    virtual bool getAttackSourceMtx(sead::Matrix34f* mtx) { return false; }

    // FIXME: incomplete. Return dummy Base Proc Link
    virtual ksys::act::BaseProcLink* getAttacker();

    virtual ksys::act::BaseProcLink* getDamageSourceProcLink();

    virtual s32 isDamageSourceObjectMaybe() { return 0; }

    virtual bool isSlowTime();

    /// Writes the attack direction type to @a out.
    virtual s32 getAttackDirType(s32* out) { return 0; }
    virtual s32 getAttackInfoFlagFC() { return 0; }
    virtual bool isDamageItemFlagCheckDisabled() { return false; }
    virtual void applyAttackInfoStateChangeDamage() {}
    virtual bool canTakeDamage();
    virtual void applyRequestedDamage() {}
    virtual void handleDamageForPlayer(u32* a2, u32* a3, u32* a4, u32* a5, u32* a6);
    virtual bool addDamage(s64 a2, s32 damage, s32 df48, s32 minDmg, s32 f50, s32 f54, s32 f40);
    virtual void onApplyDamage() {}

    virtual s32 getDamageFromTypeIndex(s32 damageTypeMaybe);

    void clearCallbacks();
    void resetDamageInfo();
    bool checkDamageFlag32AtLevel(s32 level);
    bool checkDamageFlag1AtLevel(s32 level);
    bool checkDamageFlag2AtCurrentLevel();
    bool checkDamageFlag8AtCurrentLevel();
    bool checkDamageFlag4AtCurrentLevel();
    bool checkDamageFlag16AtCurrentLevel();
    bool checkDamageFlag16AtLevel(s32 level);
    void callDamageCallbacks(u32 a2, u32* a3, s32* a4, u32* a5, u32* a6, u32* a7, u64 a8);
    s64 calcMaybe();

    inline void tryBuffDamage(s32& damage);
    inline void tryApplyDamageRecovery(s32& damage);

protected:
    /* 0x40 */ s32 mField_40 = 0;
    /* 0x44 */ s32 mDamage = 0;
    /* 0x48 */ s32 mField_48 = 0;
    /* 0x4c */ s32 mMinDmg = 0;
    /* 0x50 */ s32 mField_50 = -1;
    /* 0x54 */ s32 mField_54 = -1;
    /* 0x58 */ s32 mFlags2 = 0;
    /* 0x5c */ s32 mDamageType = 0;
    /* 0x60 */ s32 mReactionIndex = -1;
    /* 0x64 */ u8 mField_64 = 0;
    /* 0x65 */ bool mIsOwnedByPlayer = false;
    /* 0x66 */ u8 _66[0x2];
};
KSYS_CHECK_SIZE_NX150(DamageManagerBase, 0x68);

/// Returns the actor's damage manager if it is a uking::act::DamageManagerBase.
DamageManagerBase* getDamageMgrDerived(ksys::act::Actor* actor);

/// Returns whether the actor accessed by @a accessor has damage flag 16 set at @a level.
bool checkActorDamageFlag16AtLevel(const ksys::act::ActorLinkConstDataAccess& accessor, s32 level);

}  // namespace uking::act
