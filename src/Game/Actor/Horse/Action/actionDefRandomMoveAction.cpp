#include "Game/Actor/Horse/Action/actionDefRandomMoveAction.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"

namespace uking::action {

// Request bits for NavMeshCharacter::mFlags.
static constexpr u32 cFlagApplyDesiredSpeed = 1 << 10;
static constexpr u32 cFlagApplyMaxSpeed = 1 << 11;

/// Number of positions that are tried before giving the search up.
static constexpr s32 cMaxNumTargetPosAttempts = 10;
/// Number of random directions that are tried for each attempt.
static constexpr s32 cMaxNumDirAttempts = 5;
/// Tolerance of the line of sight query on the nav mesh, in metres.
static constexpr f32 cLineOfSightTolerance = 3.5f;
/// Distance the action moves towards when no suitable target position was found.
static constexpr f32 cFallbackTargetDistance = 0.1f;

DefRandomMoveAction::DefRandomMoveAction(const InitArg& arg) : RandomMoveAction(arg) {}

// NON_MATCHING: register allocation, instruction scheduling and block layout differ; the
// constant used by the random number conversions is rematerialised instead of being kept in a
// register, and the loop counters are compared as <= instead of <.
void DefRandomMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    RandomMoveAction::enter_(params);

    auto* nav_mesh = mActor->getNavMeshCharacter();

    if (*mIsUseBasepos_s)
        mBasePos = *mBasePos_d;
    else
        mBasePos = mActor->getMtx().getTranslation();
    mSelfPos = mActor->getMtx().getTranslation();

    for (s32 i = 0; i < cMaxNumTargetPosAttempts; ++i) {
        sead::Vector3f candidate;
        for (s32 j = 0; j < cMaxNumDirAttempts; ++j) {
            const f32 angle =
                sead::GlobalRandom::instance()->getF32Range(-sead::Mathf::pi(), sead::Mathf::pi());
            sead::Matrix33f rotation;
            rotation.makeR({0.0f, angle, 0.0f});

            mRandomRadius = sead::GlobalRandom::instance()->getF32Range(0.0f, *mRadiusLimit_s);
            candidate = mBasePos + rotation * sead::Vector3f(0.0f, 0.0f, 1.0f) * mRandomRadius;

            sead::Vector3f dir = candidate - mSelfPos;
            const f32 dist = dir.normalize();
            if (dist >= *mMinMoveDistance_s &&
                dir.dot(mActor->getMtx().getBase(2)) > sead::Mathf::cos(*mMaxMoveAngle_s)) {
                if (dist > *mMaxMoveDistance_s)
                    candidate = mSelfPos + dir * *mMaxMoveDistance_s;
                break;
            }

            // If every random direction was outside of the allowed cone, rotate the facing
            // direction by a random angle inside the cone and move the minimum distance instead.
            if (j == cMaxNumDirAttempts - 1) {
                const f32 max_angle = *mMaxMoveAngle_s;
                const f32 random_angle =
                    (max_angle + max_angle) * sead::GlobalRandom::instance()->getF32() - max_angle;
                rotation.makeR({0.0f, random_angle, 0.0f});
                candidate =
                    mSelfPos + rotation * (mActor->getMtx().getBase(2) * *mMinMoveDistance_s);
                break;
            }
        }

        mCandidatePos.set(candidate.x, mSelfPos.y, candidate.z);
        mCandidateDir = mCandidatePos - mSelfPos;
        mCandidateDir.normalize();

        mMoveSpeed = sead::lerp(sead::Mathf::clampMax(*mMinMoveSpeed_s, *mMaxMoveSpeed_s),
                                *mMaxMoveSpeed_s, sead::GlobalRandom::instance()->getF32());

        if (auto* havok_ai = ksys::phys::HavokAI::instance()) {
            if (havok_ai->queryNavMeshLineOfSight(&mSelfPos, mCandidatePos, cLineOfSightTolerance,
                                                  nullptr)) {
                if (nav_mesh) {
                    nav_mesh->setSearchDirection(mActor->getMtx().getBase(2));

                    const f32 desired_speed = mMoveSpeed * 30.0f;
                    if (desired_speed >= 0.0f &&
                        sead::Mathf::abs(desired_speed) <= sead::Mathf::maxNumber()) {
                        nav_mesh->mCS.lock();
                        nav_mesh->mDesiredSpeed = desired_speed;
                        nav_mesh->mFlags.fetchOr(cFlagApplyDesiredSpeed);
                        nav_mesh->mCS.unlock();
                    }

                    const f32 max_speed = nav_mesh->mCharacter->mDesiredSpeed * 2.0f;
                    if (nav_mesh->mCharacter->mController->mMaxSpeed <= max_speed) {
                        f32 value = max_speed;
                        if (sead::Mathf::abs(max_speed) > sead::Mathf::maxNumber())
                            value = ksys::phys::NavMeshCharacterParam::cDefaultLimit;

                        nav_mesh->mCS.lock();
                        nav_mesh->mMaxSpeed = value;
                        nav_mesh->mFlags.fetchOr(cFlagApplyMaxSpeed);
                        nav_mesh->mCS.unlock();
                    }
                }
                break;
            }
        }

        if (i == cMaxNumTargetPosAttempts - 1) {
            mCandidatePos = mSelfPos + mActor->getMtx().getBase(2) * cFallbackTargetDistance;
            setFailed();
            return;
        }
    }

    mFlags.set(Flag::Changeable);
    mActor->getASList()->startAnimationMaybe(-1.0f, -1.0f, "Walk", 0, 0, true);
}

void DefRandomMoveAction::leave_() {
    RandomMoveAction::leave_();
}

void DefRandomMoveAction::loadParams_() {
    RandomMoveAction::loadParams_();
    getStaticParam(&mRadiusLimit_s, "RadiusLimit");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mMinMoveSpeed_s, "MinMoveSpeed");
    getStaticParam(&mMaxMoveDistance_s, "MaxMoveDistance");
    getStaticParam(&mMinMoveDistance_s, "MinMoveDistance");
    getStaticParam(&mMaxMoveAngle_s, "MaxMoveAngle");
    getStaticParam(&mIsUseBasepos_s, "IsUseBasepos");
    getDynamicParam(&mBasePos_d, "BasePos");
}

void DefRandomMoveAction::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* cc = mActor->getCharacterController();
    auto* nav_mesh = mActor->getNavMeshCharacter();

    if (!cc) {
        setFailed();
        return;
    }

    if (!nav_mesh || !nav_mesh->mHavokAI) {
        cc->setSpeed(0.0f);
        return;
    }

    RandomMoveAction::calc_();
    cc->updateVelocity(cc->mVelocity);
}

// NON_MATCHING: the candidate position is copied field by field instead of with a wide move pair
// (sead::Vector3f::operator= copies the components one at a time).
s32 DefRandomMoveAction::collectTargetPosCandidates(TargetPosCandidateList* list,
                                                    ksys::phys::NavMeshCharacter* nav_mesh) {
    if (list->mCandidates.size() < list->mCandidates.capacity()) {
        TargetPosCandidate* node = list->mFreeList;
        if (node)
            list->mFreeList = node->mNext;
        node->mPos = mCandidatePos;
        list->mCandidates.pushBack(node);
    }

    return -1;
}

void DefRandomMoveAction::resumeNavMeshMove(ksys::phys::CharacterController* cc,
                                            ksys::phys::NavMeshCharacter* nav_mesh) {
    RandomMoveAction::resumeNavMeshMove(cc, nav_mesh);
}

}  // namespace uking::action
