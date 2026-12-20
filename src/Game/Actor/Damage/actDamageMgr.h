#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/System/actMessageReceiverAttackGuarded.h"
#include "Game/Actor/System/actMessageReceiverAttackHadNoEffect.h"
#include "Game/Actor/System/actMessageReceiverAttackJustGuarded.h"
#include "Game/Actor/System/actMessageSenderAttackHadNoEffect.h"
#include "Game/Actor/System/actMessageSenderWeaponHitNoDamage.h"
#include "Game/Actor/actMessageSender.h"

namespace ksys::res {
class DamageParam;
}

namespace gsys {
class Model;
}

namespace uking::act {

class SensorAttackInfo;

/// The stasis rune's damage bookkeeping for a single actor.
/// Its layout is not modelled yet; it is only ever used through a pointer.
class StasisDamageRecord;

/// Resets the stasis damage record @a record.
/// The body (0x71006d99f4) has not been decompiled yet; only its signature is known.
void resetStasisDamageRecord(StasisDamageRecord* record);
/// Resets the stasis flash colour of @a model.
/// The body (0x71006da8e4) has not been decompiled yet; only its signature is known.
void resetStasisFlashColor(StasisDamageRecord* record, gsys::Model* model);

bool isAttackSpHitTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* link, u32 flags);
f32 getAttackSpHitDamageRatio(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);
s32 getSpAffectDamage(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);
bool isOneHitObliteratorBaseProcLink(ksys::act::BaseProcLink* link, s32 check_active);
bool isMotorcycleFromAccess(ksys::act::ActorLinkConstDataAccess* accessor);
/// Writes the position stored in the motorcycle accessed by @a accessor to @a out and returns
/// whether the motorcycle's flag is set. The body (0x71002c8330) has not been decompiled yet;
/// only its signature is known.
bool getMotorcycleVec1178AndFlagFromAccessMaybe(ksys::act::ActorLinkConstDataAccess* accessor,
                                                sead::Vector3f* out);
bool isSilentKillableLink(ksys::act::BaseProcLink* link, ksys::act::Actor* actor);
bool canSilentKillFromLink(ksys::act::BaseProcLink* link, ksys::act::Actor* actor);
bool accIsBulletDamageScaleEnabled(ksys::act::ActorLinkConstDataAccess* accessor);
f32 accGetBulletDamageScale(ksys::act::ActorLinkConstDataAccess* accessor);
void calcAttackDamageFromImpactMaybe(s32* damage, s32* impulse, s32* damageType,
                                     ksys::act::Actor* actor, SensorAttackInfo* info);

/// The concrete damage manager that actors use.
///
/// Only the members needed by the damage calculation code are modelled so far.
class DamageMgr : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgr, DamageManagerBase)
public:
    /// Sends a message to the attacker to let it know the attack was guarded.
    class GuardMessageSender : public MessageSender {
    public:
        explicit GuardMessageSender(ksys::act::Actor& actor)
            : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

        void* getUserData() override { return nullptr; }

    private:
        static constexpr u32 cMessageType = 0x0800003f;
    };

    /// Sends a message to the attacker to let it know an attack in the middle of a guard window
    /// was guarded.
    class JustGuardMessageSender : public MessageSender {
    public:
        explicit JustGuardMessageSender(ksys::act::Actor& actor)
            : MessageSender(&actor.getMessageTransceiver(), cMessageType) {}

        void* getUserData() override { return nullptr; }

    private:
        static constexpr u32 cMessageType = 0x0800003e;
    };

    explicit DamageMgr(ksys::act::Actor* actor);

    void resetDamage() override;
    void calcDamage() override;
    bool allocStruct20(sead::Heap* heap) override;
    void preDelete1() override;

    /// Whether the actor currently has a counter-attack window open.
    bool isCounterState() const { return mCounterFlags & 2; }

    /// Resets only the damage bookkeeping, without touching the message receivers.
    void resetDamageState();
    /// Updates the actor's maximum impulse from the impulse thresholds of its damage parameter.
    void updateMaxImpulseFromDamageParam();
    /// Updates whether the actor is considered to be standing on the ground or a ragdoll.
    void updateFallDamageState();

    /// Calculates "special" (elemental) damage such as lightning or drowning.
    bool calcSpecialDamage(s32* damage, s32* impulse, s32* shieldBreakPower, s32* reactionType,
                           s32* damageType, s32* attackReactionType);

    /// Applies damage of the given @a damageType to the actor and runs the damage callbacks.
    bool applyDamageOfType(s32 damageType, s32 callbackEventId, s32 counterFlag, s32 damage,
                           s32 impulse, s32 minDmg, s32 reactionType, s32 attackDamageType,
                           s32 damageCauseFlags);

    /// Writes the actor's current position to @a pos and returns whether it was written.
    bool getPosition(sead::Vector3f* pos) override;

    virtual void calcDrowningDamage(s32* damage, s32* impulse, s32* shieldBreakPower,
                                    s32* reactionType, s32* damageType, s32* attackReactionType);

    /// Returns whether attacks coming from @a link should be ignored.
    virtual bool shouldIgnoreAttackFrom(ksys::act::BaseProcLink* link);

    /// Maximum impulse damage a single hit can deal to the actor.
    virtual s32 getMaxImpulseDamage();
    /// Returns whether impulse damage coming from @a link should be ignored.
    virtual bool shouldIgnoreImpulseDamage(ksys::act::BaseProcLink* link);
    virtual void applyRequestedAttackDamage();
    virtual void applyRequestedImpulseDamage();

    /// Returns whether the actor's current ice state can be broken by an attack.
    virtual bool isIceBreakableByAtk();

    bool calcAttackDamage(s32* damage, s32* impulse, s32* shieldBreakPower, s32* reactionType,
                          s32* damageType, s32* attackReactionType);

    s32 getDamageReactionTypeFromAttack(SensorAttackInfo* info);
    bool isReactionOnlyAttack(SensorAttackInfo* info);
    bool getWeakPointTransform(sead::Vector3f* pos, sead::Vector3f* offset, sead::Vector3f* out,
                               ksys::res::DamageParam* param, s32 index);
    void applyIceBreakDamageRatio(s32 mode, s32* damage, s32* shieldBreakPower, s32* impulse,
                                  s32* reactionType, s32* damageType);

    ksys::res::DamageParam* getActorDamageParam();

    /// Sets the defense level that is added to the actor's defense power.
    void setDefenceAddLevel(s32 level) { mDefenceAddLevel = level; }

    /// Sets the scale the impulse needed to damage the actor is multiplied by.
    /// The body (0x71006d81d8) has not been decompiled yet; only its signature is known.
    void setImpulseThresholdScale(f32 scale);

    s32 getDamageFromTypeIndex(s32 damageTypeMaybe) override;

    /// Returns how many stasis damage records are stored for this actor.
    s32 getStasisDamageRecordCount() const;
    /// Returns whether a stasis blow is queued for this actor.
    bool hasStasisDamageQueued() const;
    /// Returns whether the queued stasis damage has @a flag set.
    bool checkQueuedStasisDamageFlag(s32 flag) const;

private:
    /* 0x68 */ s32 mDefenceAddLevel = 0;
    /* 0x6c */ s32 mSensorAttackInfoIndex = -1;
    /// Maximum incoming damage that still counts as being guarded.
    /* 0x70 */ s32 mGuardPower = 0;
    /* 0x74 */ f32 mReduceAncientEnemyDamage = 1.0f;
    /// How wet the actor currently is, in [0, 1]. Lightning damage is scaled by how dry it is.
    /* 0x78 */ f32 mWetnessLevel = 0.0f;
    /// Damage of the attack that is currently being applied; accumulated from impulse sources.
    /* 0x7c */ s32 mCurrentDamage = 0;
    /// Scales the maximum impulse derived from the damage parameter.
    /* 0x80 */ f32 mMaxImpulseScale = 1.0f;
    /// Highest Y position the actor has reached since it last touched the ground.
    /* 0x84 */ f32 mFallHighestPosY = 0.0f;
    /* 0x88 */ s32 _88 = -1;

public:
    /// Attack/damage flags. See DamageMgr::checkDamageFlags.
    /* 0x8c */ u32 mDamageFlags = 0;

private:
    /* 0x90 */ u32 _90 = 0;
    /* 0x94 */ u32 _94 = 0;
    /* 0x98 */ u32 _98 = 0;
    /* 0x9c */ sead::Vector3f _9c = sead::Vector3f::zero;
    /* 0xa8 */ sead::Vector3f _a8 = sead::Vector3f::zero;
    /* 0xb4 */ sead::Vector3f _b4 = sead::Vector3f::zero;
    /// Position of the actor's chemical object when lightning damage was applied.
    /* 0xc0 */ sead::Vector3f mChemicalPos = sead::Vector3f::zero;
    /* 0xcc */ sead::Vector3f _cc = sead::Vector3f::zero;
    /* 0xd8 */ JustGuardMessageSender mJustGuardSender;
    /* 0xf0 */ MessageReceiverAttackJustGuarded mAttackJustGuardedReceiver;
    /* 0x128 */ GuardMessageSender mGuardMessageSender;
    /* 0x140 */ MessageReceiverAttackGuarded mAttackGuardedReceiver;
    /* 0x178 */ MessageSenderAttackHadNoEffect mAttackHadNoEffectSender;
    /* 0x1a8 */ MessageReceiverAttackHadNoEffect mAttackHadNoEffectReceiver;
    /* 0x1f0 */ s32 _1f0 = 0;
    /* 0x1f8 */ MessageSenderWeaponHitNoDamage mWeaponHitNoDamageSender;
    /// Mask of attack direction types that the actor ignores.
    /* 0x210 */ u16 mDirTypeMask = 0;
    /// Damage types whose damage calculation is skipped entirely (bit N for damage type N).
    /* 0x212 */ u16 mDisabledDamageTypeFlags = 0;
    /// Damage types whose resulting damage is forced to zero (bit N for damage type N).
    /* 0x214 */ u8 mZeroedDamageTypeFlags = 0;
    /* 0x215 */ u8 _215 = 0;

public:
    /// Counter-attack state flags. Bit 0 enables the actor's counter sensor, bit 1 marks the
    /// counter window as open and bit 3 enables weak point damage.
    /* 0x216 */ u16 mCounterFlags = 9;

private:
    /// Damage events that were applied this frame: bit 0 is set for normal damage, bits 1 and 2
    /// for guard damage and bit 3 for another reaction. Set by calcDamage and cleared by
    /// resetDamage/resetDamageState.
    /* 0x218 */ u8 mAppliedDamageFlags = 0;
    /// Only ever zeroed together with mAppliedDamageFlags; its meaning is not known yet.
    /* 0x219 */ u8 _219 = 0;
    /* 0x21a */ u8 _21a[6];
    /// The stasis damage record used to apply a queued stasis blow.
    /* 0x220 */ StasisDamageRecord* mStasisDamageRecord = nullptr;
    /* 0x228 */ f32 mStasisTimer = 0.0f;
};

}  // namespace uking::act
