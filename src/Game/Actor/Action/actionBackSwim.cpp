#include "Game/Actor/Action/actionBackSwim.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

// NON_MATCHING: The first VFRValue address is saved in an extra register across parameter clearing.
BackSwim::BackSwim(const InitArg& arg) : WaterFloatBase(arg) {}

BackSwim::~BackSwim() = default;

bool BackSwim::init_(sead::Heap* heap) {
    return WaterFloatBase::init_(heap);
}

void BackSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatBase::enter_(params);
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    mTimer.reset(f32(*mTime_s));
    mSteepContactTimer.reset(20.0f);
    mSpeed.value = mSpeed.prev_value = mActor->getVelocity().length();
    act::getActorRotationMatrix2(&mRotationMtx, mActor);
    mRotSpeed.value = mRotSpeed.prev_value = mActor->getAngVelocity().length();

    // The controller starts with the length of a vector with the same speed on all three axes.
    const sead::Vector3f speed{mSpeed.value, mSpeed.value, mSpeed.value};
    cc->setSpeed(speed.length() * 30.0f);
    act::setCharacterControllerFrontDir(cc, -mActor->getMtx().getBase(2));
    mFlags.set(Flag::Changeable);

    auto* as_list = mActor->getASList();
    if (as_list && as_list->hasAS("SwimBack"))
        playAS("SwimBack", true, 0, 0, -1.0f);
}

void BackSwim::leave_() {
    WaterFloatBase::leave_();
}

void BackSwim::loadParams_() {
    WaterFloatBase::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getStaticParam(&mDecelRatio_s, "DecelRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsCheckCliff_s, "IsCheckCliff");
}

// NON_MATCHING: Only the operands of the final Z velocity multiplication are swapped.
void BackSwim::calc_() {
    WaterFloatBase::calc_();
    auto* cc = mActor->getCharacterController();
    if (!cc || (*mIsCheckCliff_s && isBackPathBlocked())) {
        setFailed();
        return;
    }

    const auto up = getUpDir(cc);
    auto away = mActor->getMtx().getTranslation();
    away -= *mTargetPos_d;
    ksys::util::projectOnPlane(&away, away, up);
    const f32 distance = away.normalize();
    act::getActorRotationMatrix(&mRotationMtx, mActor);

    const f32 finish_dist = *mFinishDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    if (distance > finish_dist && mTimer.value <= sead::Mathf::epsilon()) {
        setFinished();
        return;
    }

    if (act::hasSteepContact(mActor, false)) {
        mSteepContactTimer.update();
        if (mSteepContactTimer.value <= sead::Mathf::epsilon())
            setFailed();
    } else {
        mSteepContactTimer.reset(10.0f);
    }
    const bool time_up = mTimer.value <= sead::Mathf::epsilon();
    if (!time_up)
        mTimer.update();

    mRotSpeed.lerp(*mRotSpd_s, 0.24f, *mRotSpd_s * 0.2f, *mRotSpd_s * 0.05f);
    sead::Vector3f forward;
    mActor->getMtx().getBase(forward, 2);
    ksys::util::projectOnPlane(&forward, forward, getUpDir(cc));
    forward.normalize();

    if ((-away).dot(forward) >= sead::Mathf::cos(sead::Mathf::piHalf())) {
        act::rotateMatrixTowardsDir(&mRotationMtx, -away, getUpDir(cc), true, *mRotAddRatio_s,
                                    *mRotSpd_s, *mRotSpd_s * 0.1f);
        mSpeed.lerp(*mSpeed_s, 0.08f);
    } else {
        act::rotateMatrixTowardsDir(&mRotationMtx, -away, getUpDir(cc), true, *mRotAddRatio_s,
                                    *mRotSpd_s, *mRotSpd_s * 0.4f);
        mSpeed.lerp(*mSpeed_s * *mDecelRatio_s, 0.1f);
    }
    mSpeed.updateStats();

    sead::Vector3f velocity;
    mActor->getMtx().getBase(velocity, 2);
    velocity *= mSpeed.value * -30.0f;
    velocity.y = mFloatSpeedY;
    cc->setVelocity(velocity);
    act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
}

bool BackSwim::isBackPathBlocked() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    auto away = pos - *ai::getEnemyTargetPos(mActor);
    away.y = 0.0f;
    away.normalize();
    auto target = pos;
    target += away * 5.0f;
    if (!act::checkNavMeshLineOfSightFromActorToTarget(mActor, &target, nullptr, 3.0f))
        return true;

    auto face = ksys::phys::HavokAI::instance()->queryNavMeshLineOfSight(nullptr, target, 3.0f);
    if (face.isValid() && ksys::phys::getNavMeshFaceType(&face) != 6)
        return true;
    return false;
}

}  // namespace uking::action
