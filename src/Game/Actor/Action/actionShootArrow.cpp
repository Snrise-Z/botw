#include "Game/Actor/Action/actionShootArrow.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

ShootArrow::ShootArrow(const InitArg& arg) : ActionEx(arg) {}

bool ShootArrow::isChangeable() const {
    return false;
}

void ShootArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);

    playShootAS();

    auto* actor = mActor;
    const sead::Vector3f velocity = actor->getVelocity();
    mSpeedVFR.value = mSpeedVFR.prev_value = velocity.length();

    sead::Vector3f ang_vel{0.0f, 0.0f, 0.0f};
    ang_vel.y = actor->getAngVelocity().y;
    mTurnAngularVelocity = ang_vel.length();
    mAngularVelocityVFR.value = ang_vel;
    mAngularVelocityVFR.prev_value = ang_vel;

    mHasShot = false;
}

void ShootArrow::loadParams_() {
    if (!mActor->getParam())
        return;

    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mOffsetRangeMin_s, "OffsetRangeMin");
    getStaticParam(&mOffsetRangeMax_s, "OffsetRangeMax");
    getStaticParam(&mOffsetRateByDist_s, "OffsetRateByDist");
    getStaticParam(&mOffsetRangeMinOutOfScreen_s, "OffsetRangeMinOutOfScreen");
    getStaticParam(&mOffsetRangeMaxOutOfScreen_s, "OffsetRangeMaxOutOfScreen");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mASName_s, "ASName");
}

void ShootArrow::calc_() {
    if (uking::ai::checkASTriggerEvent(mActor, 71, nullptr, 0, 0)) {
        sead::Vector3f pos;
        sead::Vector3f dir;
        if (calcShootTargetPos(&pos, &dir))
            shootArrow(&dir, &pos);
        else
            shootArrow(&dir, nullptr);
        mHasShot = true;
    }

    applyMoveReduce();

    if (isFinishedAS(0, 0)) {
        setFinished();
        return;
    }

    if (mHasShot)
        return;

    uking::ai::requestEquippedWeaponAction(mActor, *mWeaponIdx_s, 4);
}

// NON_MATCHING: register allocation and spill slot choices differ (the actor's front direction is
// spilled instead of staying in registers, and the branch on the shoot distance is laid out the
// other way round); the computed values and the control flow are identical.
bool ShootArrow::calcShootTargetPos(sead::Vector3f* pos, sead::Vector3f* dir) {
    const sead::Matrix34f& mtx = mActor->getMtx();
    const sead::Vector3f front_dir{mtx(0, 2), mtx(1, 2), mtx(2, 2)};
    const sead::Vector3f target = *mTargetPos_d;

    sead::Vector3f target_dir{target.x - mtx(0, 3), 0.0f, target.z - mtx(2, 3)};
    const f32 target_dist = target_dir.normalize();

    // The side offset is applied along the axis perpendicular to the direction to the target.
    sead::Vector3f side_dir = target_dir.cross(sead::Vector3f::ey);
    side_dir.normalize();

    const f32 offset_rate = target_dist * *mOffsetRateByDist_s + 1.0f;
    f32 offset_min = *mOffsetRangeMin_s * offset_rate;
    if (target_dist >= 40.0f)
        offset_min = sead::Mathf::clampMin(offset_min, *mOffsetRangeMinOutOfScreen_s);

    f32 offset_max = *mOffsetRangeMax_s * offset_rate;
    if (!cam::isInCameraFrustum(mtx.getTranslation())) {
        offset_min = *mOffsetRangeMinOutOfScreen_s;
        offset_max = *mOffsetRangeMaxOutOfScreen_s;
    }

    sead::GlobalRandom* rng = sead::GlobalRandom::instance();
    if (offset_min > offset_max) {
        offset_min = 0.0f;
        offset_max = 1.0f;
    }
    const f32 offset = rng->getF32Range(offset_min, offset_max);
    const f32 sign = static_cast<f32>(static_cast<s32>(rng->getU32() & 2) - 1);
    side_dir *= offset * sign;

    // The arrow spawns at least 3.5 units in front of the actor.
    const f32 target_dx = target.x - mtx(0, 3);
    const f32 target_dz = target.z - mtx(2, 3);
    const f32 shoot_dist = sead::Mathf::clampMin(
        sead::Mathf::sqrt(target_dx * target_dx + target_dz * target_dz), 3.5f);
    *dir = mtx.getTranslation() + front_dir * shoot_dist;
    dir->y = target.y;
    *dir += side_dir;

    if (shoot_dist >= 4.5f) {
        const sead::Vector3f origin = mtx.getTranslation() + sead::Vector3f::ey;
        const sead::Vector3f diff = *dir - origin;
        if (diff.y < 0.0f) {
            const sead::Vector3f horizontal_dir{diff.x, 0.0f, diff.z};
            const f32 angle = sead::Mathf::atan2(sead::Mathf::abs(diff.y), horizontal_dir.length());
            if (angle >= 0.5235988f) {
                *pos = origin + front_dir * 2.5f;
                return true;
            }
        }
    }
    return false;
}

void ShootArrow::applyMoveReduce() {
    applyMoveReduceToCharacterController();
    applyAngVelReduceToCharacterController();
}

void ShootArrow::applyMoveReduceToCharacterController() {
    mSpeedVFR *= *mStopSpeedRatio_s;
    mSpeedVFR.updateStats();

    if (auto* cc = mActor->getCharacterController()) {
        const sead::Matrix34f& mtx = mActor->getMtx();
        const sead::Vector3f front_dir{mtx(0, 2), mtx(1, 2), mtx(2, 2)};
        uking::act::setCharacterControllerFrontDir(cc, front_dir);
        cc->setSpeed(mSpeedVFR.value * 30.0f);
    }
}

void ShootArrow::applyAngVelReduceToCharacterController() {
    mAngularVelocityVFR *= *mStopRotSpeedRatio_s;
    mAngularVelocityVFR.updateStats();

    if (auto* cc = mActor->getCharacterController())
        cc->setAngularVelocity(mAngularVelocityVFR.value * 30.0f);
}

void ShootArrow::playShootAS() {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

void ShootArrow::shootArrow(sead::Vector3f* dir, sead::Vector3f* pos) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->incrementShotArrowCount();

    uking::ai::requestEquippedWeaponShootArrow(mActor, *mWeaponIdx_s, dir, 0, pos, nullptr, 1.0f);
}

}  // namespace uking::action
