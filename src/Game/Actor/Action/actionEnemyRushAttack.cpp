#include "Game/Actor/Action/actionEnemyRushAttack.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::action {

// Request bits for NavMeshCharacter::mFlags.
static constexpr u32 cFlagApplyDesiredSpeed = 1 << 10;
static constexpr u32 cFlagApplyMaxSpeed = 1 << 11;

EnemyRushAttack::EnemyRushAttack(const InitArg& arg) : RandomMoveAction(arg) {}

EnemyRushAttack::~EnemyRushAttack() = default;

bool EnemyRushAttack::init_(sead::Heap* heap) {
    return RandomMoveAction::init_(heap);
}

// NON_MATCHING: instruction scheduling and register allocation of the nav mesh speed clamp.
void EnemyRushAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    RandomMoveAction::enter_(params);

    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    ksys::phys::NavMeshCharacter* nav_mesh = mActor->getNavMeshCharacter();

    if (!cc) {
        setFailed();
        return;
    }

    mSelfPos = mActor->getMtx().getTranslation();
    mCandidatePos = mSelfPos;
    mTargetPos = *mTargetPos_d;
    mTargetPosValid = true;
    mTimer.reset(30.0f, -1.0f);

    if (!updateTargetPosMaybe(true)) {
        setFailed();
        return;
    }

    if (nav_mesh) {
        mSavedSpeed = nav_mesh->mCharacter->mController->mSpeed;

        const f32 desired_speed = *mSpeed_s * 30.0f;
        if (desired_speed >= 0.0f && sead::Mathf::abs(desired_speed) <= sead::Mathf::maxNumber()) {
            nav_mesh->mCS.lock();
            nav_mesh->mDesiredSpeed = desired_speed;
            nav_mesh->mFlags.fetchOr(cFlagApplyDesiredSpeed);
            nav_mesh->mCS.unlock();
        }

        const f32 max_speed = nav_mesh->mCharacter->mDesiredSpeed * 1.5f;
        if (nav_mesh->mCharacter->mController->mMaxSpeed <= max_speed) {
            f32 value = max_speed;
            if (sead::Mathf::abs(max_speed) > sead::Mathf::maxNumber())
                value = ksys::phys::NavMeshCharacterParam::cDefaultLimit;

            nav_mesh->mCS.lock();
            nav_mesh->mMaxSpeed = value;
            nav_mesh->mFlags.fetchOr(cFlagApplyMaxSpeed);
            nav_mesh->mCS.unlock();
        }

        f32 speed = mSavedSpeed * 2.0f;
        if (sead::Mathf::abs(speed) > sead::Mathf::maxNumber())
            speed = ksys::phys::NavMeshCharacterParam::cDefaultLimit;
        nav_mesh->mCharacter->mController->mSpeed = speed;

        nav_mesh->setGoalDistanceTolerance(*mGoalDistanceTolerance_s);
    }

    playAS(mASKeyName_s.cstr(), false, 0, 0, -1.0f);
    uking::ai::addDamageCallback(mActor, 4, &mDamageCallback);
}

void EnemyRushAttack::leave_() {
    ksys::phys::InstanceSet* physics = mActor->getPhysics();
    if (auto* body_set = physics->findBodyGroupByName(uking::act::getStr_Atk())) {
        if (!body_set->getRigidBodies().isEmpty()) {
            if (auto* body = body_set->getRigidBody(0))
                body->setContactLayer(ksys::phys::ContactLayer::SensorNoHit);
        }
    }

    uking::ai::removeDamageCallbackTiming(mActor, &mDamageCallback);

    if (ksys::phys::NavMeshCharacter* nav_mesh = mActor->getNavMeshCharacter()) {
        f32 speed = mSavedSpeed;
        if (sead::Mathf::abs(speed) > sead::Mathf::maxNumber())
            speed = ksys::phys::NavMeshCharacterParam::cDefaultLimit;
        nav_mesh->mCharacter->mController->mSpeed = speed;
    }

    RandomMoveAction::leave_();
}

void EnemyRushAttack::loadParams_() {
    RandomMoveAction::loadParams_();
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mDisableUpdateTargetRadius_s, "DisableUpdateTargetRadius");
    getStaticParam(&mGoalDistanceTolerance_s, "GoalDistanceTolerance");
    getStaticParam(&mMovePredictionRate_s, "MovePredictionRate");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: register allocation of the positions and the select used for the distance check.
void EnemyRushAttack::calc_() {
    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    ksys::phys::NavMeshCharacter* nav_mesh = mActor->getNavMeshCharacter();

    if (!cc) {
        setFailed();
        return;
    }

    if (!nav_mesh) {
        cc->setSpeed(0.0f);
        return;
    }

    const sead::Vector3f& pos = mActor->getMtx().getTranslation();
    const sead::Vector3f& target = *mTargetPos_d;
    const f32 dx = target.x - pos.x;
    const f32 dy = target.y - pos.y;
    const f32 dz = target.z - pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

    if (dist < 25.0f) {
        f32 speed = (25.0f - dist) / 12.5f + 2.0f;
        speed *= mSavedSpeed;
        if (speed > mSavedSpeed * 4.0f)
            speed = mSavedSpeed * 4.0f;
        if (sead::Mathf::abs(speed) > sead::Mathf::maxNumber())
            speed = ksys::phys::NavMeshCharacterParam::cDefaultLimit;
        nav_mesh->mCharacter->mController->mSpeed = speed;
    }

    if (nav_mesh->mPathQueryHandler) {
        RandomMoveAction::calc_();
        cc->updateVelocity(cc->mVelocity);
    }

    if (uking::act::hasAttackInfo(mActor)) {
        setFinished();
        return;
    }

    const sead::Vector3f& goal = nav_mesh->getSearchGoalPos();
    if (sead::Mathf::isNan(goal.x) || sead::Mathf::isNan(goal.y) || sead::Mathf::isNan(goal.z))
        return;

    const f32 goal_dx = goal.x - pos.x;
    f32 goal_dy = goal.y - pos.y;
    f32 goal_dz = goal.z - pos.z;
    f32 goal_dist = sead::Mathf::sqrt(goal_dx * goal_dx + goal_dy * goal_dy + goal_dz * goal_dz);
    if (goal_dist >= *mGoalDistanceTolerance_s * 3.0f)
        return;

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFailed();
}

// NON_MATCHING: stack frame layout and register allocation; one extra callee-saved register is
// used.
bool EnemyRushAttack::updateTargetPosMaybe(bool force) {
    if (!mTargetPosValid && !force)
        return false;

    mSelfPos = mActor->getMtx().getTranslation();

    const f32 rate = *mMovePredictionRate_s;
    const f32 predicted_x = (mTargetPos_d->x - mTargetPos.x) * rate + mTargetPos_d->x;
    const f32 predicted_z = (mTargetPos_d->z - mTargetPos.z) * rate + mTargetPos_d->z;

    const f32 dx = predicted_x - mSelfPos.x;
    const f32 dz = predicted_z - mSelfPos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    sead::Vector3f dir(dx, 0.0f, dz);
    dir.normalize();

    if (dist >= *mDisableUpdateTargetRadius_s) {
        sead::Vector3f start = mSelfPos;
        start.y += 1.0f;

        sead::Vector3f end;
        end.x = (mTargetPos_d->x - mTargetPos.x) * rate + mTargetPos_d->x;
        end.y = (mTargetPos_d->y - mTargetPos.y) * rate + mTargetPos_d->y + 1.0f;
        end.z = (mTargetPos_d->z - mTargetPos.z) * rate + mTargetPos_d->z;

        ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
        query.setGroundHit(ksys::phys::GroundHit::HitAll);
        query.enableLayer(ksys::phys::ContactLayer::EntityNPC);
        query.enableLayer(ksys::phys::ContactLayer::EntityObject);
        query.enableLayer(ksys::phys::ContactLayer::EntityGround);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);
        query.setStart(start);
        query.setEnd(end);
        if (query.worldRayCast(ksys::phys::ContactLayerType::Entity))
            mTargetPosValid = false;

        if (!mTargetPosValid && !force)
            return false;
    } else {
        mTargetPosValid = false;
        if (!force)
            return false;
    }

    return findRandomReachableTargetPos(
        dist + *mDisableUpdateTargetRadius_s * 0.75f * mActor->getScale().x, 0.0f, dir);
}

// NON_MATCHING: register allocation of the rotation matrix computation.
bool EnemyRushAttack::findRandomReachableTargetPos(f32 distance, f32 angle,
                                                   const sead::Vector3f& dir) {
    const f32 random_angle = (angle + angle) * sead::GlobalRandom::instance()->getF32() - angle;

    sead::Matrix33f rotation;
    rotation.makeR({0.0f, random_angle, 0.0f});

    const sead::Vector3f candidate = mSelfPos + rotation * dir * distance;

    if (ksys::phys::HavokAI* havok_ai = ksys::phys::HavokAI::instance()) {
        if (havok_ai->queryNavMeshLineOfSight(&mSelfPos, candidate, 10.0f, nullptr)) {
            mCandidatePos = candidate;
            mTargetPos = *mTargetPos_d;
            return true;
        }
    }

    return false;
}

// NON_MATCHING: the candidate position is copied field by field instead of with a wide move pair.
s32 EnemyRushAttack::collectTargetPosCandidates(TargetPosCandidateList* list,
                                                ksys::phys::NavMeshCharacter* nav_mesh) {
    updateTargetPosMaybe(false);

    if (list->mCandidates.size() < list->mCandidates.capacity()) {
        TargetPosCandidate* node = list->mFreeList;
        if (node)
            list->mFreeList = node->mNext;
        node->mPos = mCandidatePos;
        list->mCandidates.pushBack(node);
    }

    return *mUpdateTargetPosInterval_s;
}

}  // namespace uking::action
