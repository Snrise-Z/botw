#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/System/actMessageSenderAttackHadNoEffect.h"
#include "Game/Actor/actMessageSender.h"

namespace ksys::res {
class DamageParam;
}

namespace uking::act {

class SensorAttackInfo;

bool isAttackSpHitTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* link, u32 flags);
f32 getAttackSpHitDamageRatio(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);
s32 getSpAffectDamage(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);
bool isOneHitObliteratorBaseProcLink(ksys::act::BaseProcLink* link, s32 a2);
bool isMotorcycleFromAccess(ksys::act::ActorLinkConstDataAccess* accessor);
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

    explicit DamageMgr(ksys::act::Actor* actor)
        : DamageManagerBase(actor), mGuardMessageSender(*actor), mAttackHadNoEffectSender(*actor) {}

    /// Whether the actor currently has a counter-attack window open.
    bool isCounterState() const { return mCounterFlags & 2; }

    /// Writes the actor's current position to @a pos and returns whether it was written.
    bool getPosition(sead::Vector3f* pos) override;

    virtual void calcDrowningDamage();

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

    /// Sets the scale the impulse needed to damage the actor is multiplied by.
    /// The body (0x71006d81d8) has not been decompiled yet; only its signature is known.
    void setImpulseThresholdScale(f32 scale);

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
    /* 0x78 */ f32 _78 = 0;
    /* 0x7c */ f32 _7c = 1.0f;
    /* 0x80 */ f32 _80 = 1.0f;
    /* 0x84 */ s32 _84 = 0;
    /* 0x88 */ s32 _88 = -1;

public:
    /// Attack/damage flags. See DamageMgr::checkDamageFlags.
    /* 0x8c */ u32 mDamageFlags = 0;

private:
    /* 0x90 */ u8 _90[0x98];
    /* 0x128 */ GuardMessageSender mGuardMessageSender;
    /* 0x140 */ u8 _140[0x38];
    /* 0x178 */ MessageSenderAttackHadNoEffect mAttackHadNoEffectSender;
    /* 0x1a8 */ u8 _1a8[0x68];
    /// Mask of attack direction types that the actor ignores.
    /* 0x210 */ u16 mDirTypeMask = 0;
    /* 0x212 */ u16 _212 = 0;
    /* 0x214 */ u16 _214 = 0;

public:
    /// Counter-attack state flags. Bit 1 marks the counter window as open and bit 3 enables weak
    /// point damage; bit 0 is toggled together with the actor's sensor.
    /* 0x216 */ u16 mCounterFlags{};
};

}  // namespace uking::act
