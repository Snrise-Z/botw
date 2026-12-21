#include "Game/Actor/AI/aiEnemyShootAttackExplosives.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyShootAttackExplosives::EnemyShootAttackExplosives(const InitArg& arg)
    : EnemyBaseArrowAttack(arg) {}

EnemyShootAttackExplosives::~EnemyShootAttackExplosives() = default;

// NON_MATCHING: pure codegen difference. The isEquippedWeaponArrowNockedState1Maybe call, the
// distance threshold check, the direction vector, the nav mesh query and the child changes all
// match the original; the compiler keeps the actor's position components in general-purpose
// registers instead of reloading them while the direction vector is built, and assigns the
// position and parameter-pack temporaries to different stack slots.
void EnemyShootAttackExplosives::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!uking::ai::isEquippedWeaponArrowNockedState1Maybe(mActor, *mWeaponIdx_s)) {
        EnemyBaseArrowAttack::enter_(params);
        return;
    }

    bool is_reachable = false;
    if (getActor()) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = actor_pos.x - mTargetPos_d->x;
        const f32 dz = actor_pos.z - mTargetPos_d->z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) >= *mExplosivesAvoidDist_s) {
            changeToAttackChild();
            return;
        }

        sead::Vector3f dir(actor_pos.x - mTargetPos_d->x, 0.0f, actor_pos.z - mTargetPos_d->z);
        dir.normalize();
        sead::Vector3f pos = *mTargetPos_d;
        pos += dir * *mExplosivesAvoidDist_s;

        is_reachable = uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(
            -1.0f, -1.0f, getActor(), pos, nullptr, -1);
    }

    if (is_reachable) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("後ずさり", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("逃走", &pack);
    }
}

// NON_MATCHING: pure codegen difference. As in enter_, the actor's position components stay live
// in general-purpose registers instead of being reloaded while the direction vector is built, and
// the parameter-pack temporaries are assigned to different stack slots; the computed direction,
// dot product, branches and child changes are identical.
void EnemyShootAttackExplosives::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed()) {
        EnemyBaseArrowAttack::calc_();
        return;
    }

    if (isCurrentChild("リロード") || isCurrentChild("後ずさり")) {
        bool is_reachable = false;
        if (getActor()) {
            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
            const f32 dx = actor_pos.x - mTargetPos_d->x;
            const f32 dz = actor_pos.z - mTargetPos_d->z;
            if (sead::Mathf::sqrt(dx * dx + dz * dz) >= *mExplosivesAvoidDist_s) {
                changeToAttackChild();
                return;
            }

            sead::Vector3f dir(actor_pos.x - mTargetPos_d->x, 0.0f, actor_pos.z - mTargetPos_d->z);
            dir.normalize();
            sead::Vector3f pos = *mTargetPos_d;
            pos += dir * *mExplosivesAvoidDist_s;

            is_reachable = uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(
                -1.0f, -1.0f, getActor(), pos, nullptr, -1);
        }

        if (is_reachable) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("後ずさり", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("逃走", &pack);
        }
        return;
    }

    if (isCurrentChild("逃走")) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        sead::Vector3f dir(mTargetPos_d->x - actor_pos.x, 0.0f, mTargetPos_d->z - actor_pos.z);
        dir.normalize();

        const sead::Vector3f forward = getActor()->getMtx().getBase(2);
        if (dir.dot(forward) <= sead::Mathf::cos(*mTurnStartAng_s)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("回転", &pack);
            return;
        }

        changeToPrepare();
        return;
    }

    if (isCurrentChild("回転")) {
        changeToPrepare();
        return;
    }

    EnemyBaseArrowAttack::calc_();
}

void EnemyShootAttackExplosives::loadParams_() {
    EnemyBaseArrowAttack::loadParams_();
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mTurnStartAng_s, "TurnStartAng");
}

}  // namespace uking::ai
