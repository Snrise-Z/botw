#include "Game/Actor/Damage/actDamageMgr.h"

#include <algorithm>

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actStruct20.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actRagdollHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::act {

static s32 getLifeOrDefault(ksys::act::Actor* actor) {
    s32* life = actor->getLife();
    return life ? *life : 1;
}

/// Returns the first non-negative impulse threshold of @a param, or -1 if all of them are
/// negative (i.e. the actor should keep the engine's default maximum impulse).
static f32 getMaxImpulseThreshold(ksys::res::DamageParam* param) {
    f32 threshold = param->mImpulseThresholdLv0.ref();
    if (threshold >= 0.0f)
        return threshold;

    threshold = param->mImpulseThresholdLv1.ref();
    if (threshold >= 0.0f)
        return threshold;

    threshold = param->mImpulseThresholdLv2.ref();
    if (threshold >= 0.0f)
        return threshold;

    threshold = param->mImpulseThresholdLv3.ref();
    if (threshold >= 0.0f)
        return threshold;

    threshold = param->mImpulseThresholdLv4.ref();
    if (threshold >= 0.0f)
        return threshold;

    return -1.0f;
}

// NON_MATCHING: only codegen differs; the compiler copies the zero vector component-wise and
// merges the stores of the base and derived fields differently.
Struct20_2::Struct20_2() {
    mField_1C = 0;
    mField_20 = sead::Vector3f::zero;
    mField_2C = 1.0f;
    mField_30 = false;
}

void Struct20_2::reset() {
    mField_1C = 0;
    mField_30 = false;

    Struct20::reset();
}

void Struct20_2::combineMaybe(ksys::act::Struct20Base* other) {
    Struct20_2* otherStruct = sead::DynamicCast<Struct20_2>(other);
    if (!otherStruct) {
        Struct20::combineMaybe(other);
        return;
    }

    mField_1C |= otherStruct->mField_1C;
    Struct20::combineMaybe(other);
    if (mField_18 == otherStruct->mField_18 && otherStruct->mField_30) {
        mField_30 = true;
        mField_20 = otherStruct->mField_20;
        mField_2C = otherStruct->mField_2C;
    }
}

// NON_MATCHING: only instruction scheduling and the order in which the member initializers are
// materialised differ; the same fields are initialised to the same values.
DamageMgr::DamageMgr(ksys::act::Actor* actor)
    : DamageManagerBase(actor), mFallHighestPosY(actor->getMtx().m[1][3]), mJustGuardSender(*actor),
      mGuardMessageSender(*actor), mAttackHadNoEffectSender(*actor),
      mWeaponHitNoDamageSender(*actor) {}

// NON_MATCHING: only codegen differs. The original copies sead::Vector3f::zero into the two
// Struct20_2 objects with wide loads/stores, while this build copies it component by component;
// the register allocation around those copies also differs.
bool DamageMgr::allocStruct20(sead::Heap* heap) {
    mStruct20_a = new (heap) Struct20_2;
    if (!mStruct20_a)
        return false;

    mStruct20_b = new (heap) Struct20_2;
    return mStruct20_b != nullptr;
}

void DamageMgr::preDelete1() {
    if (mStruct20_a) {
        delete mStruct20_a;
        mStruct20_a = nullptr;
    }
    if (mStruct20_b) {
        delete mStruct20_b;
        mStruct20_b = nullptr;
    }
}

s32 DamageMgr::getDamageFromTypeIndex(s32 damageTypeMaybe) {
    if (mDamageFlags & 0x10)
        return 1;

    return DamageManagerBase::getDamageFromTypeIndex(damageTypeMaybe);
}

// NON_MATCHING: only codegen differs; the compiler merges the intermediate store of
// mCounterFlags with the store after masking it with 0xfe5f, and schedules the stores slightly
// differently.
void DamageMgr::resetDamage() {
    DamageManagerBase::resetDamage();
    resetDamageInfo();

    mCounterFlags &= 0xfe5d;
    mCurrentDamage = 0;
    _88 = -1;
    mDamageFlags = 0;
    mAppliedDamageFlags = 0;
    _219 = 0;
    mChemicalPos = sead::Vector3f(0.0f, 0.0f, 0.0f);
    mDamageCause = -1;
    mDefenceAddLevel = 0;
    mSensorAttackInfoIndex = -1;
    mGuardPower = 0;
    mFallHighestPosY = mActor->getMtx().m[1][3];

    mAttackJustGuardedReceiver.mReceived = false;
    mAttackJustGuardedReceiver.mLink.reset();
    // The original routes this call through the vtable, so call it through a pointer.
    (&mAttackJustGuardedReceiver)->resetPayload();

    mAttackGuardedReceiver.mReceived = false;
    mAttackGuardedReceiver.mLink.reset();
    (&mAttackGuardedReceiver)->resetPayload();

    mAttackHadNoEffectReceiver.mReceived = false;
    mAttackHadNoEffectReceiver.mLink.reset();
    (&mAttackHadNoEffectReceiver)->resetPayload();

    mDisabledDamageTypeFlags = 0;
    mZeroedDamageTypeFlags = 0;
    _215 = 0;

    if (actorHasContactCollector(mActor) && !isBgGroundHit(mActor, false))
        mCounterFlags &= ~0x10;
    else
        mCounterFlags |= 0x10;
    mCounterFlags &= 0xfe5f;

    mAppliedDamageFlags = 0;

    updateMaxImpulseFromDamageParam();

    _88 = -1;
    mFlags2 = 0;
    mStasisTimer = 0.0f;
}

// NON_MATCHING: only register allocation and store scheduling differ.
void DamageMgr::resetDamageState() {
    resetDamageInfo();

    mCounterFlags &= 0xfe5d;
    mSensorAttackInfoIndex = -1;
    mCurrentDamage = 0;
    _88 = -1;
    mDamageFlags = 0;
    mAppliedDamageFlags = 0;
    _219 = 0;
    mChemicalPos = sead::Vector3f(0.0f, 0.0f, 0.0f);
    mDamageCause = -1;
}

// NON_MATCHING: only codegen differs; the compiler if-converts the final -1.0 fallback of
// getMaxImpulseThreshold() into a conditional select instead of a branch.
void DamageMgr::updateMaxImpulseFromDamageParam() {
    ksys::res::DamageParam* param = getActorDamageParam();
    if (!param || param->mIsCommonCalcImpuleDamage.ref())
        return;

    if (ksys::phys::CharacterController* controller = mActor->getCharacterController()) {
        controller->setMaxImpulse(getMaxImpulseThreshold(param) * mMaxImpulseScale);
        return;
    }

    if (ksys::phys::RigidBody* body = mActor->getMainBody())
        body->setMaxImpulse(getMaxImpulseThreshold(param) * mMaxImpulseScale);
}

// NON_MATCHING: only codegen differs; the compiler if-converts the ground/ragdoll flag update
// into a conditional select instead of branches.
void DamageMgr::updateFallDamageState() {
    ksys::act::Actor* const actor = mActor;
    DynamicActor* const dynamic_actor = sead::DynamicCast<DynamicActor>(actor);
    if (!dynamic_actor)
        return;

    mFallHighestPosY = dynamic_actor->getFallHighestPosY();

    if (!actorHasContactCollector(actor))
        return;

    bool on_ragdoll = false;
    if (dynamic_actor->mRagdollHelper && isFullRagdollActive(dynamic_actor->mRagdollHelper)) {
        ksys::phys::InstanceSet* const physics = actor->getPhysics();
        if (physics)
            on_ragdoll = physics->hasRagdollContactPoints();
    }

    const bool on_ground = isBgGroundHit(actor, false);
    if (on_ragdoll || on_ground)
        mCounterFlags |= 0x10;
    else
        mCounterFlags &= ~0x10;
}

// NON_MATCHING: only codegen differs (stack frame layout, register allocation and instruction
// scheduling, and the compiler tail-merges the checkDamageFlag1AtLevel call paths); the logic and
// the sequence of calls are the same as the original.
bool DamageMgr::calcAttackDamage(s32* damage, s32* impulse, s32* shieldBreakPower,
                                 s32* reactionType, s32* damageType, s32* attackReactionType) {
    ksys::act::Actor* const actor = mActor;

    if (!hasSensorAttackInfo(actor))
        return false;

    if (mSensorAttackInfoIndex < 0)
        return false;

    SensorAttackInfo* const info = getSensorAttackInfo(actor, mSensorAttackInfoIndex);
    if (!info)
        return false;

    if (shouldIgnoreAttackFrom(&info->mAttackerLink))
        return false;
    if (shouldIgnoreAttackFrom(&info->mDamageSourceLink))
        return false;

    if (info->hasAttackType(0x800))
        return false;
    if (info->hasAttackType(0x800))
        return false;
    if (info->hasAttackType(0x20))
        return false;
    if (info->hasAttackType(0x100))
        return false;
    if (info->hasAttackType(0x80))
        return false;

    if (info->mDirType != u32(-1) && ((1u << info->mDirType) & mDirTypeMask)) {
        mAttackHadNoEffectSender.mPayload.lock.lock();
        mAttackHadNoEffectSender.mPayload.link.acquire(actor, false);
        mAttackHadNoEffectSender.mPayload.lock.unlock();
        mAttackHadNoEffectSender.sendMessageToProcLink(&info->mAttackerLink, true);
        return false;
    }

    {
        // Swarms of bees cannot be hit by ordinary attacks.
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info->mAttackerLink, &accessor);
        if (accessor.getName() == "Enemy_Bee_Swarm")
            mDamageFlags |= 0x200000;
    }

    s32 attack_reaction_type = 0;
    if (info->hasAttackAttr(0x400000))
        attack_reaction_type = 5;
    else if (info->hasAttackAttr(0x1))
        attack_reaction_type = 1;
    else if (info->hasAttackAttr(0x2))
        attack_reaction_type = 2;
    else if (info->hasAttackAttr(0x4))
        attack_reaction_type = 3;
    *attackReactionType = attack_reaction_type;

    if (info->hasAttackAttr(0x40))
        mDamageFlags |= 0x4;
    if (info->hasAttackAttr(0x2000))
        mDamageFlags |= 0x8;
    if (info->hasAttackAttr(0x4000))
        mDamageFlags |= 0x10;
    if (info->hasAttackAttr(0x10000))
        mDamageFlags |= 0x200;
    if (info->hasAttackAttr(0x200000))
        mDamageFlags |= 0x8000;

    ksys::res::DamageParam* damage_param = nullptr;

    if (info->hasAttackAttr(0x8000000) && (damage_param = getActorDamageParam()) &&
        damage_param->mVanishAffect.ref()) {
        *reactionType = getDamageReactionTypeFromAttack(info);
        *damageType = 0x22;
        *impulse = 9999;
        *shieldBreakPower = 0;
        return true;
    }

    if (isReactionOnlyAttack(info)) {
        if (info->hasAttackType(0x1000) && (info->HitInfoBaseMaybe::mFlags & 0x8))
            mDamageFlags |= 0x40;

        *reactionType = getDamageReactionTypeFromAttack(info);
        *damage = 0;
        *impulse = 0;

        if (info->HitInfoBaseMaybe::mFlags & 0x2) {
            *damageType = 0xd;
            *shieldBreakPower = 0;
            if (static_cast<s32>(info->mDamage) <= mGuardPower)
                mGuardMessageSender.sendMessageToProcLink(&info->mAttackerLink, true);
        } else if (info->hasAttackAttr(0x8000)) {
            *damageType = 0xa;
            *shieldBreakPower = info->mShieldBreakPower;
        } else if (info->hasAttackAttr(0x100)) {
            *damageType = 0x9;
            *shieldBreakPower = info->mShieldBreakPower;
        } else if (ksys::act::isPlayerProfile(actor) ||
                   (!info->hasAttackType(0x2) && !info->hasAttackAttr(0x2) &&
                    !info->hasAttackAttr(0x4))) {
            *damageType = 0xc;
            *shieldBreakPower = info->mShieldBreakPower;
            if (static_cast<s32>(info->mDamage) <= mGuardPower)
                mGuardMessageSender.sendMessageToProcLink(&info->mAttackerLink, true);
        } else {
            *damageType = info->hasAttackType(0x8) ? 0xc : 0xb;
            *shieldBreakPower = info->mShieldBreakPower;
        }
    } else if (info->hasAttackType(0x400)) {
        *shieldBreakPower = 0;
        *reactionType = getDamageReactionTypeFromAttack(info);
        *damageType = 0x13;
        *impulse = info->mImpact;

        const s32 raw_damage = info->mDamage;
        const f32 scale = (ksys::act::hasTag(&info->mAttackerLink, 0x3a61e2a9) ||
                           ksys::act::hasTag(&info->mDamageSourceLink, 0x3a61e2a9)) ?
                              mReduceAncientEnemyDamage :
                              1.0f;
        if (raw_damage >= 1) {
            *damage =
                std::max(static_cast<s32>(static_cast<f32>(raw_damage - mDefenceAddLevel) * scale),
                         static_cast<s32>(info->mFieldB8));
        } else {
            *damage = 0;
        }
    } else if (info->hasAttackType(0x4000)) {
        *shieldBreakPower = 0;
        *reactionType = 0x12;
        *damageType = 0x1b;
        *impulse = 9999;
        *damage = info->mDamage;
    } else {
        *shieldBreakPower = 0;

        damage_param = getActorDamageParam();
        if (damage_param && damage_param->mHammerAffect.ref() && info->hasAttackAttr(0x1000)) {
            *reactionType = getDamageReactionTypeFromAttack(info);
            *damageType = 0x1e;
            *impulse = info->mImpact;
            *damage = getLifeOrDefault(actor);
        } else if (info->HitInfoBaseMaybe::mFlags & 0x4) {
            *reactionType = getDamageReactionTypeFromAttack(info);
            if (*damageType != 0x1e)
                *damageType = 0x16;
            *impulse = info->mImpact;
            *damage = getLifeOrDefault(actor);
        } else {
            bool silent_kill = false;
            if ((ksys::act::isAttClientEnabled(actor, "SleepSilentKill") ||
                 ksys::act::isAttClientEnabled(actor, "AwakeSilentKill")) &&
                info->hasAttackAttr(0x80000)) {
                if (isSilentKillableLink(&info->mAttackerLink, actor)) {
                    *reactionType = getDamageReactionTypeFromAttack(info);
                    silent_kill = true;
                } else {
                    silent_kill = canSilentKillFromLink(&info->mAttackerLink, actor);
                    *reactionType = getDamageReactionTypeFromAttack(info);
                }
            } else {
                *reactionType = getDamageReactionTypeFromAttack(info);
            }

            if (silent_kill) {
                if (*damageType != 0x1e)
                    *damageType = 0x16;
                *impulse = info->mImpact;
                *damage = info->mDamage;

                const ksys::act::GlobalParameter* global_parameter =
                    ksys::act::GlobalParameter::instance();
                if (global_parameter) {
                    const ksys::res::GParamListObjectGlobal* global =
                        global_parameter->getGlobalParam();
                    if (global) {
                        *damage = static_cast<s32>(global->mSilentAttackRatio.ref() *
                                                   static_cast<f32>(*damage));
                        *damage = static_cast<s32>(damage_param->mSillentKillMultRatio.ref() *
                                                   static_cast<f32>(*damage));
                        *damage += damage_param->mSillentKillAddDamage.ref();
                    }
                }
                mDamageFlags |= 0x400;
            } else {
                calcAttackDamageFromImpactMaybe(damage, impulse, damageType, actor, info);

                if (*damageType != 0x1e) {
                    if (info->mDamage != 0) {
                        const s32 raw_damage = *damage;
                        const f32 scale =
                            (ksys::act::hasTag(&info->mAttackerLink, 0x3a61e2a9) ||
                             ksys::act::hasTag(&info->mDamageSourceLink, 0x3a61e2a9)) ?
                                mReduceAncientEnemyDamage :
                                1.0f;
                        if (raw_damage >= 1) {
                            *damage = std::max(
                                static_cast<s32>(static_cast<f32>(raw_damage - mDefenceAddLevel) *
                                                 scale),
                                static_cast<s32>(info->mFieldB8));
                        } else {
                            *damage = 0;
                        }

                        s32 level = 0;
                        if (info->hasAttackAttr(0x4000))
                            level = 1;
                        else if (info->hasAttackType(0x8))
                            level = 2;
                        if (!checkDamageFlag1AtLevel(level))
                            *damage = 0;
                    }
                } else {
                    *damage = getLifeOrDefault(actor);
                }
            }
        }

        if (!isIceBreakableByAtk()) {
            if (!(mDamageFlags & 0x400)) {
                if (ksys::act::isEnemyProfile(actor) || ksys::act::isPreyOrSwarm(actor)) {
                    if (info->hasAttackAttr(0x20000) && *damage > 0) {
                        *damage = static_cast<s32>(DamageInfoMgr::getCriticalAttackRatio() *
                                                   static_cast<f32>(*damage));
                        if (damage_param->mIsCriticalBlowOff.ref())
                            *damageType = 0x16;
                        mDamageFlags |= 0x80;
                    }

                    if (checkDamageFlag16AtCurrentLevel() && info->hasAttackAttr(0x100000))
                        mDamageFlags |= 0x800;
                }

                if (damage_param && info->hasAttackAttr(0x80)) {
                    bool weak_point_hit = false;
                    bool force_reaction = false;
                    for (s32 i = 0; i < 2; ++i) {
                        f32 calc_area;
                        f32 area;
                        bool no_ui;
                        if (i == 0) {
                            calc_area = damage_param->mWeakPointCalcArea.ref();
                            area = damage_param->mWeakPointArea.ref();
                            no_ui = damage_param->mWeakPointNoUIFlag.ref();
                        } else {
                            calc_area = damage_param->mWeakPointCalcArea2.ref();
                            area = damage_param->mWeakPointArea2.ref();
                            no_ui = damage_param->mWeakPointNoUIFlag2.ref();
                        }

                        if (calc_area <= 0.0f)
                            continue;

                        sead::Vector3f pos;
                        sead::Vector3f calc_offset;
                        sead::Vector3f weak_offset;
                        weak_offset.x = area;
                        if (!getWeakPointTransform(&pos, &calc_offset, &weak_offset, damage_param,
                                                   i))
                            continue;

                        const f32 dx = info->mPosition.x - (pos.x + calc_offset.x);
                        const f32 dy = info->mPosition.y - (pos.y + calc_offset.y);
                        const f32 dz = info->mPosition.z - (pos.z + calc_offset.z);
                        if (sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz) > calc_area)
                            continue;

                        f32 vx = info->mLinearVelocity.x;
                        f32 vy = info->mLinearVelocity.y;
                        f32 vz = info->mLinearVelocity.z;
                        const f32 speed = sead::Mathf::sqrt(vx * vx + vy * vy + vz * vz);
                        if (speed > 0.0f) {
                            const f32 inv = 1.0f / speed;
                            vx *= inv;
                            vy *= inv;
                            vz *= inv;
                        }

                        const f32 ox = info->mPosition.x - (pos.x + weak_offset.x);
                        const f32 oy = info->mPosition.y - (pos.y + weak_offset.y);
                        const f32 oz = info->mPosition.z - (pos.z + weak_offset.z);
                        const f32 proj = vx * ox + vy * oy + vz * oz;
                        const f32 rx = ox - vx * proj;
                        const f32 ry = oy - vy * proj;
                        const f32 rz = oz - vz * proj;
                        if (sead::Mathf::sqrt(rx * rx + ry * ry + rz * rz) > weak_offset.x)
                            continue;

                        weak_point_hit = true;
                        force_reaction = no_ui || info->mContactLayer !=
                                                      ksys::phys::ContactLayer::SensorAttackPlayer;
                        break;
                    }

                    if ((mCounterFlags & 8) && weak_point_hit) {
                        *damage = static_cast<s32>(damage_param->mWeakPointRatio.ref() *
                                                   static_cast<f32>(*damage));
                        *damageType = 0x16;
                        const u32 old_flags = mDamageFlags;
                        mDamageFlags = old_flags | 1;
                        if (force_reaction)
                            mDamageFlags = old_flags | 0x2001;
                    }
                }
            }

            if (ksys::act::hasTag(actor, 0x17044493)) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&info->mDamageSourceLink, &accessor);
                if (accIsBulletDamageScaleEnabled(&accessor)) {
                    *damage = static_cast<s32>(accGetBulletDamageScale(&accessor) *
                                               static_cast<f32>(*damage));
                }
            }

            if (isAttackSpHitTarget(actor, &info->mDamageSourceLink, mDamageFlags & 1)) {
                *damage =
                    static_cast<s32>(getAttackSpHitDamageRatio(actor, &info->mDamageSourceLink) *
                                     static_cast<f32>(*damage));
                *damage += getSpAffectDamage(actor, &info->mDamageSourceLink);
                mDamageFlags |= 2;
            }

            if ((mDamageFlags & 0xc83) == 0 && info->hasAttackAttr(0x2000000)) {
                f32 ratio = 1.5f;
                const ksys::act::GlobalParameter* global_parameter =
                    ksys::act::GlobalParameter::instance();
                if (global_parameter && global_parameter->getGlobalParam())
                    ratio = global_parameter->getGlobalParam()->mBooerangAttackRatio.ref();
                *damage = static_cast<s32>(ratio * static_cast<f32>(*damage));
                mDamageFlags |= 0x10000;
            }
        }

        if (isOneHitObliteratorBaseProcLink(&info->mDamageSourceLink, 1)) {
            const ksys::res::DamageParam* one_hit_param = getActorDamageParam();
            if (*damage > 0 || (one_hit_param && one_hit_param->mHammerAffect.ref())) {
                *damage = actor->getMaxLife();
                *damageType = 0x1e;
                mDamageFlags |= 0x80;
                *reactionType = getDamageReactionTypeFromAttack(info);
                *impulse = info->mImpact;

                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&info->mDamageSourceLink, &accessor);
                actor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                        ksys::MessageType(0x080000e0), nullptr, true);
            }
        }

        {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&info->mDamageSourceLink, &accessor)) {
                if (isMotorcycleFromAccess(&accessor))
                    mDamageFlags |= 0x800000;
            }
        }

        if (info->hasAttackAttr(0x8000))
            mDamageFlags |= 0x20;
        if (info->hasAttackAttr(0x40000))
            mDamageFlags |= 0x100;
        if (info->hasAttackAttr(0x1000000))
            mDamageFlags |= 0x40000;
        if (info->hasAttackAttr(0x40000000))
            mDamageFlags |= 0x80000;
    }

    *damage = static_cast<s32>(static_cast<f32>(*damage));
    applyIceBreakDamageRatio(2, damage, shieldBreakPower, impulse, reactionType, damageType);
    return *damageType != -1;
}

}  // namespace uking::act
