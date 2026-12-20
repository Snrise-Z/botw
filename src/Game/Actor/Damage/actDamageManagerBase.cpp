#include "Game/Actor/Damage/actDamageManagerBase.h"
#include <math/seadMathCalcCommon.h>
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/actLifeRecoveryInfo.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGeneral.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::act {

// Compiler seems to combine zero(0) writes to (0x0 ,0x8) and (0x10, 0x18)
// when writing the vtable and Actor.
// The original Compiler writes (0x8, 0x10) in one 'stp', and writes 0x0 and 0x18 individually with
// 'str'. The rest seems to fall out of sync due to that, but it's otherwise functionally the same.
// NON_MATCHING: Incorrect order.
DamageManagerBase::DamageManagerBase(ksys::act::Actor* actor) : IDamageManager(actor) {}

u32 DamageManagerBase::getDamage() {
    u32 result;
    if (canTakeDamage())
        result = mDamage;
    else
        result = 0LL;

    return result;
}

bool DamageManagerBase::applyDamage(s32& life) {
    auto* param_list = mActor->getParam()->getRes().mGParamList;

    const ksys::res::GParamListObjectGeneral& params = *param_list->getGeneral();
    if (params.mIsLifeInfinite.ref()) {
        // Since life is infinite, we don't need to modify the damage or life.
        // But we still call the "callback" as if damage was done.
        onApplyDamage();
        return false;
    }

    s32 damage = getDamage();
    if (damage >= 1) {
        if (ksys::act::isPlayerProfile(mActor)) {
            if (getAttacker()->hasProc()) {
                tryBuffDamage(damage);
            }
        }
    }

    tryApplyDamageRecovery(damage);

    // Actually deal damage
    onApplyDamage();
    f32 old_life = life;
    life = std::max(0, life - damage);
    bool did_damage = old_life != life;

    return did_damage;
}

void DamageManagerBase::tryBuffDamage(s32& damage) {
    if (!aoc::HardModeManager::instance()) {
        return;
    }

    if (!aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode)) {
        return;
    }

    if (!aoc::HardModeManager::instance()->isHardModeChangeOn(
            aoc::HardModeManager::HardModeChange::ApplyDamageMultiplier)) {
        return;
    }

    ksys::act::ActorLinkConstDataAccess acc;
    ksys::act::acquireActor(getAttacker(), &acc);
    if (aoc::HardModeManager::shouldApplyMasterModeDamageMultiplier(acc)) {
        aoc::HardModeManager::buffDamage(damage);
    }
}

void DamageManagerBase::tryApplyDamageRecovery(s32& damage) {
    if (!aoc::HardModeManager::instance()) {
        return;
    }

    if (!aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode)) {
        return;
    }

    if (!aoc::HardModeManager::instance()->isHardModeChangeOn(
            uking::aoc::HardModeManager::HardModeChange::EnableLifeRegen)) {
        return;
    }

    if (!mActor->getLifeRecoverInfo()) {
        return;
    }

    // Take damage from extra HP1, and modify damage.
    // Returns true if damage remains? No more regen?
    ksys::act::LifeRecoverInfo* life_recovery_info = mActor->getLifeRecoverInfo();
    if (life_recovery_info->onApplyDamage(damage)) {
        // Update flags and counter.
        life_recovery_info->onApplyDamage_0();
    }
}

s32 DamageManagerBase::getNumCallbacks() {
    // More like number of supported event types, than number of callbacks.
    // These seem to return a fixed number for each different DamageManager class.
    return 0;
}

bool DamageManagerBase::initCallbacks(sead::Heap*) {
    // Does nothing in the Base class, and doesn't seem like any of the known classes actually
    // override this yet.
    return true;
}

// NON_MATCHING: resetDamageInfo() is inlined and its zero-fill stores to mDamageCauseFlags..mMinDmg
// are scheduled before the mActor->getParam() load instead of after it.
void DamageManagerBase::resetDamage() {
    resetDamageInfo();

    const ksys::act::ActorParam* actor_param = mActor->getParam();
    if (!actor_param)
        return;

    const ksys::res::DamageParam* damage_param = actor_param->getRes().mDamageParam;
    if (!damage_param)
        return;

    if (!DamageInfoMgr::instance())
        return;

    mReactionIndex =
        DamageInfoMgr::instance()->getReactionTable().getIndex(damage_param->mKeyString.ref());
}

void DamageManagerBase::resetDamageInfo() {
    mDamageCauseFlags = 0;
    mDamage = 0;
    mImpulse = 0;
    mMinDmg = 0;
    mReactionType = -1;
    asm("");  // Stop combining the two -1 stores into one 64-bit store
    mDamageType = -1;
    mDamageCause = 0;
}

bool DamageManagerBase::checkDamageFlag32AtLevel(s32 level) {
    if (!DamageInfoMgr::instance())
        return false;

    const s32 idx = mReactionIndex;
    if (idx < 0)
        return false;

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady())
        return false;

    return DamageInfoMgr::instance()->getDamagesArray()[idx].mReactions[level] & 0x20;
}

bool DamageManagerBase::checkDamageFlag1AtLevel(s32 level) {
    if (!DamageInfoMgr::instance())
        return false;

    const s32 idx = mReactionIndex;
    if (idx < 0)
        return false;

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady())
        return false;

    return DamageInfoMgr::instance()->getDamagesArray()[idx].mReactions[level] & 0x1;
}

bool DamageManagerBase::checkDamageFlag2AtCurrentLevel() {
    if (!DamageInfoMgr::instance())
        return false;

    if (mReactionIndex < 0)
        return false;

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady())
        return false;

    const s32 type = getDamageFromTypeIndex(getReactionType());

    if (!DamageInfoMgr::instance())
        return false;

    if (mReactionIndex < 0)
        return false;

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady())
        return false;

    if (!(DamageInfoMgr::instance()->getDamagesArray()[mReactionIndex].mReactions[type] & 0x2))
        return false;

    return !isDamageItemFlagCheckDisabled();
}

// NON_MATCHING: Identical instructions, but the two return blocks are laid out in a different
// order (the original falls through to the epilogue from the false path).
bool DamageManagerBase::checkDamageFlag8AtCurrentLevel() {
    if (!DamageInfoMgr::instance())
        return false;

    const s32 idx = mReactionIndex;
    if (idx < 0)
        return false;

    const sead::Buffer<DamageReactionTable::Reaction>& array =
        DamageInfoMgr::instance()->getDamagesArray();
    if (!array.isBufferReady())
        return false;

    const DamageReactionTable::Reaction& reaction = array[idx];
    const s32 type = getDamageFromTypeIndex(getReactionType());

    return reaction.mReactions[type] & 0x8 && !isDamageItemFlagCheckDisabled();
}

bool DamageManagerBase::checkDamageFlag4AtCurrentLevel() {
    const s32 type = getDamageFromTypeIndex(getReactionType());

    if (mDamageFlagOverride & 1)
        return true;

    if (mDamageFlagOverride & 2)
        return false;

    if (!DamageInfoMgr::instance())
        return false;

    const s32 idx = mReactionIndex;
    if (idx < 0)
        return false;

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady())
        return false;

    return DamageInfoMgr::instance()->getDamagesArray()[idx].mReactions[type] & 0x4;
}

bool DamageManagerBase::checkDamageFlag16AtLevel(s32 level) {
    if (mDamageFlagOverride & 4)
        return true;

    if (mDamageFlagOverride & 8)
        return false;

    if (!DamageInfoMgr::instance())
        return false;

    const s32 idx = mReactionIndex;
    if (idx < 0)
        return false;

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady())
        return false;

    return DamageInfoMgr::instance()->getDamagesArray()[idx].mReactions[level] & 0x10;
}

ksys::act::BaseProcLink* DamageManagerBase::getAttacker() {
    return &ksys::act::getDummyBaseProcLink();
}

ksys::act::BaseProcLink* DamageManagerBase::getDamageSourceProcLink() {
    return &ksys::act::getDummyBaseProcLink();
}

// NON_MATCHING: Same instructions and control flow, but the no-attacker path tail-calls
// getDamageDir() instead of branching to the shared epilogue, so one callee-saved register differs.
bool DamageManagerBase::getDamageDirNormalized(sead::Vector3f* dir) {
    ksys::act::BaseProcLink* attacker = getAttacker();
    if (!attacker->hasProc())
        return getDamageDir(dir);

    // The accessor is kept in a scope so that it is destroyed before the getDamageDir() fallback.
    f32 len;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(attacker, &accessor);

        const sead::Matrix34f& attacker_mtx = accessor.getActorMtx();
        const sead::Vector3f& attacker_vel = ksys::act::acc::getVelocity(accessor);
        const sead::Matrix34f& mtx = mActor->getMtx();
        const sead::Vector3f& vel = mActor->getVelocity();

        const f32 x = (mtx.m[0][3] - vel.x) - (attacker_mtx.m[0][3] - attacker_vel.x);
        const f32 z = (mtx.m[2][3] - vel.z) - (attacker_mtx.m[2][3] - attacker_vel.z);

        dir->x = x;
        dir->y = 0.0f;
        dir->z = z;

        len = sead::Mathf::sqrt(x * x + z * z);
        if (len > 0.0f) {
            const f32 inv_len = 1.0f / len;
            dir->x *= inv_len;
            dir->z *= inv_len;
        }
    }

    if (len != 0.0f)
        return true;

    return getDamageDir(dir);
}

bool DamageManagerBase::isSlowTime() {
    return isSlowTimeMaybe();
}

bool DamageManagerBase::allocStruct20(sead::Heap* heap) {
    mStruct20_a = new (heap) Struct20;
    if (!mStruct20_a) {
        return false;
    }

    mStruct20_b = new (heap) Struct20;
    return mStruct20_b != nullptr;
}

void DamageManagerBase::preDelete1() {
    if (mStruct20_a) {
        delete mStruct20_a;
        mStruct20_a = nullptr;
    }
    if (mStruct20_b) {
        delete mStruct20_b;
        mStruct20_b = nullptr;
    }
}

bool DamageManagerBase::canTakeDamage() {
    u32 damageTypeMaybe = getDamageFromTypeIndex(getReactionType());
    if (!DamageInfoMgr::instance()) {
        return false;
    }

    s32 idx = mReactionIndex;
    if (idx < 0) {
        return false;
    }

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady()) {
        return false;
    }

    DamageReactionTable::Reaction& item = DamageInfoMgr::instance()->getDamagesArray()[idx];
    return item.mReactions[damageTypeMaybe] & 0x1;
}

void DamageManagerBase::handleDamageForPlayer(u32* damage, u32* impulse, u32* min_dmg,
                                              u32* reaction_type, u32* damage_type) {
    Struct20* currentStruct = sead::DynamicCast<Struct20>(mStruct20_b);
    if (!currentStruct) {
        return;
    }

    *damage = currentStruct->mField_8;
    *impulse = currentStruct->mField_C;
    *reaction_type = currentStruct->mField_14;
    *damage_type = currentStruct->mField_18;
    *min_dmg = currentStruct->mField_10;
}

bool DamageManagerBase::addDamage(s64 damage_cause, s32 damage, s32 impulse, s32 minDmg,
                                  s32 reactionType, s32 damageType, s32 damageCauseFlags) {
    mDamage += damage;
    mImpulse += impulse;
    mMinDmg += minDmg;

    if (mDamageType >= damageType) {
        return false;
    }

    mReactionType = reactionType;
    mDamageType = damageType;
    mDamageCauseFlags = damageCauseFlags;

    return true;
}

s32 DamageManagerBase::getDamageFromTypeIndex(s32 damageTypeMaybe) {
    if (damageTypeMaybe == 3) {
        return 2;
    }

    return 0;
}

void DamageManagerBase::clearCallbacks() {
    if (mCallbacks.isBufferReady()) {
        const s32 size = mCallbacks.size();
        for (s32 i = 0; i < size; ++i)
            mCallbacks.getBufferPtr()[i] = nullptr;
    }

    resetDamage();
}

void DamageManagerBase::callDamageCallbacks(u32 event_id, u32* damage, s32* impulse,
                                            u32* min_damage, u32* reaction_type, u32* damage_type,
                                            u64 damage_info) {
    if (!mCallbacks.isBufferReady())
        return;

    for (ksys::act::DamageCallback* callback = mCallbacks[event_id]; callback;
         callback = callback->mNext) {
        callback->call(damage, impulse, min_damage, reaction_type, damage_type, damage_info);
    }
}

void Struct20::combineMaybe(ksys::act::Struct20Base* other) {
    Struct20* otherStruct = sead::DynamicCast<Struct20>(other);
    if (!otherStruct) {
        return;
    }

    mField_8 += otherStruct->mField_8;
    mField_C += otherStruct->mField_C;
    mField_10 += otherStruct->mField_10;
    if (mField_18 < otherStruct->mField_18) {
        mField_14 = otherStruct->mField_14;
        mField_18 = otherStruct->mField_18;
    }
}

// NON_MATCHING: The logic is complete and matches; only instruction selection, register allocation
// and block layout differ (e.g. the source-velocity sign selection uses conditional selects in the
// original but branches here, and the vector normalization is reasoned about differently).
bool DamageManagerBase::getDamageDirection(sead::Vector3f* dir) {
    if (*getAttacker() == *getDamageSourceProcLink()) {
        ksys::act::BaseProcLink* source = getDamageSourceProcLink();
        if (source->hasProc() && ksys::act::isNotLivingCreature(source)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            source = getDamageSourceProcLink();
            ksys::act::acquireActor(source, &accessor);

            s32 axis_type = 0;
            if (accessor.hasTag(0xc2fabc5f))
                axis_type = 1;
            else if (accessor.hasTag(0x5bf3ede5))
                axis_type = 2;

            if (axis_type != 0) {
                const sead::Matrix34f& mtx = accessor.getActorMtx();
                sead::Vector3f axis;
                if (axis_type == 1)
                    axis.set(mtx.m[0][1], mtx.m[1][1], mtx.m[2][1]);
                else
                    axis.set(mtx.m[0][2], mtx.m[1][2], mtx.m[2][2]);

                const sead::Vector3f& attacker_vel = ksys::act::acc::getVelocity(accessor);
                const sead::Matrix34f& self_mtx = mActor->getMtx();
                const sead::Vector3f& self_vel = mActor->getVelocity();
                sead::Vector3f diff;
                diff.x = (self_mtx.m[0][3] - self_vel.x) - (mtx.m[0][3] - attacker_vel.x);
                diff.y = (self_mtx.m[1][3] - self_vel.y) - (mtx.m[1][3] - attacker_vel.y);
                diff.z = (self_mtx.m[2][3] - self_vel.z) - (mtx.m[2][3] - attacker_vel.z);
                // The original also stores the unaligned difference before overwriting it.
                dir->set(diff);

                if (axis.dot(diff) < 0.0f)
                    dir->set(-axis.x, -axis.y, -axis.z);
                else
                    dir->set(axis.x, axis.y, axis.z);

                return true;
            }

            const sead::Vector3f& attacker_vel = ksys::act::acc::getVelocity(accessor);
            dir->set(attacker_vel);
            if (dir->normalize() != 0.0f && (dir->x != 0.0f || dir->y != 0.0f || dir->z != 0.0f))
                return true;

            const sead::Matrix34f& mtx = accessor.getActorMtx();
            const sead::Matrix34f& self_mtx = mActor->getMtx();
            const sead::Vector3f& self_vel = mActor->getVelocity();
            dir->x = (self_mtx.m[0][3] - self_vel.x) - (mtx.m[0][3] - attacker_vel.x);
            dir->y = 0.0f;
            dir->z = (self_mtx.m[2][3] - self_vel.z) - (mtx.m[2][3] - attacker_vel.z);

            if (dir->normalize() == 0.0f)
                return false;

            return true;
        }
    }

    s32 attack_dir_type;
    getAttackDirType(&attack_dir_type);

    ksys::act::BaseProcLink* attacker = getAttacker();
    if (!attacker->hasProc())
        return getDamageDir(dir);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(attacker, &accessor);

    if (attack_dir_type == -1) {
        const sead::Matrix34f& mtx = accessor.getActorMtx();
        const sead::Vector3f& attacker_vel = ksys::act::acc::getVelocity(accessor);
        const sead::Matrix34f& self_mtx = mActor->getMtx();
        const sead::Vector3f& self_vel = mActor->getVelocity();
        dir->x = (self_mtx.m[0][3] - self_vel.x) - (mtx.m[0][3] - attacker_vel.x);
        dir->y = 0.0f;
        dir->z = (self_mtx.m[2][3] - self_vel.z) - (mtx.m[2][3] - attacker_vel.z);

        if (dir->normalize() == 0.0f)
            return getDamageDir(dir);

        dir->normalize();
        return true;
    }

    if (getReactionType() == 2 && attack_dir_type == 4) {
        if (!accessor.isPlayerProfile() || !ksys::act::isRidingActor(&accessor)) {
            const sead::Matrix34f& mtx = accessor.getActorMtx();
            sead::Vector3f v(mtx.m[0][2], 0.0f, mtx.m[2][2]);
            v.normalize();
            dir->set(v);
            return true;
        }

        ksys::act::BaseProcLink* source = getDamageSourceProcLink();
        if (source->hasProc()) {
            ksys::act::ActorLinkConstDataAccess source_accessor;
            ksys::act::acquireActor(source, &source_accessor);
            const sead::Vector3f& source_vel = ksys::act::acc::getVelocity(source_accessor);

            const sead::Matrix34f& mtx = accessor.getActorMtx();
            const sead::Vector3f& attacker_vel = ksys::act::acc::getVelocity(accessor);
            const sead::Matrix34f& self_mtx = mActor->getMtx();
            const sead::Vector3f& self_vel = mActor->getVelocity();
            sead::Vector3f v;
            v.x = (self_mtx.m[0][3] - self_vel.x) - (mtx.m[0][3] - attacker_vel.x);
            v.y = 0.0f;
            v.z = (self_mtx.m[2][3] - self_vel.z) - (mtx.m[2][3] - attacker_vel.z);

            if (v.normalize() != 0.0f) {
                const f32 dot = v.dot(source_vel);
                sead::Vector3f axis;
                axis.set(dot < 0.0f ? -source_vel.x : source_vel.x, 0.0f,
                         dot < 0.0f ? -source_vel.z : source_vel.z);
                axis.normalize();
                dir->set(axis);
                return true;
            }
        }
    }

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    const sead::Vector3f& attacker_vel = ksys::act::acc::getVelocity(accessor);
    const sead::Matrix34f& self_mtx = mActor->getMtx();
    const sead::Vector3f& self_vel = mActor->getVelocity();
    dir->x = (self_mtx.m[0][3] - self_vel.x) - (mtx.m[0][3] - attacker_vel.x);
    dir->y = 0.0f;
    dir->z = (self_mtx.m[2][3] - self_vel.z) - (mtx.m[2][3] - attacker_vel.z);

    if (dir->normalize() == 0.0f)
        return getDamageDir(dir);

    f32 ratio = 1.0f;
    if (ksys::act::GlobalParameter::instance()) {
        const ksys::res::GParamListObjectGlobal* global_param =
            ksys::act::GlobalParameter::instance()->getGlobalParam();
        if (global_param)
            ratio = global_param->mAtDirTypeAffectRatio.ref();
    }

    if (ratio >= 1.0f) {
        if (attack_dir_type == 2) {
            const f32 x = dir->x;
            dir->x = dir->z;
            dir->z = -x;
        } else if (attack_dir_type == 3) {
            const f32 x = dir->x;
            dir->x = -dir->z;
            dir->z = x;
        }
    } else if (ratio > 0.0f) {
        f32 angle = 0.0f;
        if (attack_dir_type == 2)
            angle = sead::Mathf::pi() / 2.0f;
        else if (attack_dir_type == 3)
            angle = -sead::Mathf::pi() / 2.0f;
        sead::rotateY(dir, ratio * angle);
    }

    return true;
}

}  // namespace uking::act
