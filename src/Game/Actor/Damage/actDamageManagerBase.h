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
#include "KingSystem/Physics/physMaterialMask.h"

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

/// Returns whether @a damageType is one of the damage types that apply a hit impact force.
bool isHitImpactForceDamageTypeMaybe(s32 damageType);

/// Returns whether @a damageType is one of the damage types that apply a large hit impact force.
/// The body (0x7100736b68) has not been decompiled yet; only its signature is known.
bool isLargeHitImpactDamageTypeMaybe(s32 damageType);

/// Returns whether @a damageType is one of the damage types (6, 7 and 8) that make the thrown
/// actions consider the actor to have hit something.
/// The body (0x7100736bbc) has not been decompiled yet; only its signature is known.
bool isThrownHitDamageTypeMaybe(s32 damageType);

/// Returns whether @a dirType is one of the sideways attack directions ("Left" or "Right"),
/// which rotate the damage direction by a quarter turn.
/// The body (0x71007a4064) has not been decompiled yet; only its signature is known.
bool isSideAttackDirTypeMaybe(s32 dirType);

/// Returns the derived damage manager of @a actor, or nullptr if the actor has none.
DamageManagerBase* getDamageMgrDerived(ksys::act::Actor* actor);

/// Impact multiplier for the weapon that caused the damage (0x71006d8de8).
f32 getAttackerWeaponImpactScale(DamageManagerBase* damage_mgr);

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
    s32 getImpulse() override { return mImpulse; }
    s32 getMinDmg() override { return mMinDmg; }
    s32 getReactionType() override { return mReactionType; }
    s32 getDamageType() override { return mDamageType; }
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
    virtual s64 getDamagePos() { return 0; }
    virtual s64 getDamageNormal() { return 0; }
    virtual bool getPosition(sead::Vector3f* pos) { return false; }
    virtual bool getDamageDir(sead::Vector3f* dir) { return false; }

    /// Writes the normalized damage direction to @a dir. Falls back to getDamageDir() when there
    /// is no attacker to compute a direction from.
    virtual bool getDamageDirNormalized(sead::Vector3f* dir);

    /// Writes the direction the damage came from to @a dir.
    virtual bool getDamageDirection(sead::Vector3f* dir);

    virtual bool getHitDirection(sead::Vector3f* dir) { return false; }
    virtual s32 getDamageImpulse() { return 0; }
    virtual const ksys::phys::MaterialMask* getAttackOtherMaterialMask() { return nullptr; }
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
    virtual void handleDamageForPlayer(u32* damage, u32* impulse, u32* min_dmg, u32* reaction_type,
                                       u32* damage_type);
    virtual bool addDamage(s64 damage_cause, s32 damage, s32 impulse, s32 minDmg, s32 reactionType,
                           s32 damageType, s32 damageCauseFlags);
    virtual void onApplyDamage() {}

    virtual s32 getDamageFromTypeIndex(s32 damageTypeMaybe);

    void clearCallbacks();
    /// Removes every registered damage callback and frees the callback buffer.
    /// The body (0x7100d2d424) has not been decompiled yet; only its signature is known, and the
    /// name is a guess.
    void deleteCallbacks();
    void resetDamageInfo();
    bool checkDamageFlag32AtLevel(s32 level);
    bool checkDamageFlag1AtLevel(s32 level);
    bool checkDamageFlag2AtCurrentLevel();
    bool checkDamageFlag8AtCurrentLevel();
    bool checkDamageFlag4AtCurrentLevel();
    bool checkDamageFlag16AtCurrentLevel();
    bool checkDamageFlag16AtLevel(s32 level);
    void callDamageCallbacks(u32 event_id, u32* damage, s32* impulse, u32* min_damage,
                             u32* reaction_type, u32* damage_type, u64 damage_info);
    s64 calcMaybe();

    inline void tryBuffDamage(s32& damage);
    inline void tryApplyDamageRecovery(s32& damage);

    /// How the damage was applied (see mDamageCause).
    s32 getDamageCause() const { return mDamageCause; }

protected:
    /// Damage cause flags of the strongest attack received. Written by addDamage() but not read
    /// by any decompiled function yet.
    /* 0x40 */ s32 mDamageCauseFlags = 0;
    /// Damage accumulated from all received attacks.
    /* 0x44 */ s32 mDamage = 0;
    /// Impulse accumulated from all received attacks.
    /* 0x48 */ s32 mImpulse = 0;
    /* 0x4c */ s32 mMinDmg = 0;
    /// Reaction type of the strongest attack received (-1 when none).
    /* 0x50 */ s32 mReactionType = -1;
    /// Damage type of the strongest attack received (-1 when none).
    /* 0x54 */ s32 mDamageType = -1;
    /* 0x58 */ s32 mFlags2 = 0;
    /// How the damage was applied: 0 for a sensor attack, 2 for shield surfing, 3 for shield
    /// damage received, etc. Controls which data the derived damage managers use.
    /* 0x5c */ s32 mDamageCause = 0;
    /* 0x60 */ s32 mReactionIndex = -1;
    /// Forces the result of the reaction flag checks: bit 0 forces a reaction, bit 1 suppresses
    /// it, bit 2 forces a secondary reaction and bit 3 suppresses that one.
    /* 0x64 */ u8 mDamageFlagOverride = 0;
    /* 0x65 */ bool mIsOwnedByPlayer = false;
    // Reserved padding: never written or read by any function in the binary.
    /* 0x66 */ u8 _66[0x2];
};
KSYS_CHECK_SIZE_NX150(DamageManagerBase, 0x68);

/// Returns the actor's damage manager if it is a uking::act::DamageManagerBase.
DamageManagerBase* getDamageMgrDerived(ksys::act::Actor* actor);

/// Returns whether the actor accessed by @a accessor has damage flag 16 set at @a level.
bool checkActorDamageFlag16AtLevel(const ksys::act::ActorLinkConstDataAccess& accessor, s32 level);

/// Returns whether the actor accessed by @a accessor has damage flag 4 set at @a level.
/// The body (0x71006de73c) has not been decompiled yet; only its signature is known.
bool checkActorDamageFlag4AtLevel(const ksys::act::ActorLinkConstDataAccess& accessor, s32 level);

}  // namespace uking::act
