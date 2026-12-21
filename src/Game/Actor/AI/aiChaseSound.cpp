#include "Game/Actor/AI/aiChaseSound.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ChaseSound::ChaseSound(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChaseSound::~ChaseSound() = default;

// NON_MATCHING: the compiler schedules the loads for the position subtraction in a different
// order; the arithmetic and results are identical.
void ChaseSound::enter_(ksys::act::ai::InlineParamPack* params) {
    resetEnemyLODCount(mActor);
    if (mRayCastRequest) {
        mRayCastRequest->release();
        mRayCastRequest = nullptr;
    }

    mSoundPos = mActor->getMtx().getTranslation();
    mFarDist = 30.0f;

    // Only the horizontal direction to the target matters for the turn check.
    sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();

    if (dir.dot(mActor->getMtx().getBase(2)) >= sead::Mathf::cos(*mTurnDir_s)) {
        if (!selectChaseChild())
            setFailed();
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("回転", &pack);
    }
}

// NON_MATCHING: the compiler loads the target and actor position components in a different order
// before computing the distance; the distance and branch are identical.
bool ChaseSound::selectChaseChild() {
    if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, mTargetPos_d, nullptr, -1)) {
        if (isCurrentChild("直線追跡"))
            return false;

        mSoundPos = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mSoundPos, "TargetPos", -1);
        changeChild("直線追跡", &pack);
        return true;
    }

    const f32 dist = (*mTargetPos_d - mActor->getMtx().getTranslation()).length();
    if (dist < *mNearDist_s) {
        if (isCurrentChild("近場追跡"))
            return false;

        mSoundPos = *mTargetPos_d;
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mSoundPos, "TargetPos", -1);
        changeChild("近場追跡", &pack);
        return true;
    }

    if (isCurrentChild("遠方追跡"))
        return false;
    changeToFarChase();
    return true;
}

void ChaseSound::leave_() {
    if (mRayCastRequest) {
        mRayCastRequest->release();
        mRayCastRequest = nullptr;
    }
}

// NON_MATCHING: the compiler gives the look-at position copy and the parameter name strings
// separate stack slots instead of sharing one, so the frame is larger; the logic is identical.
void ChaseSound::calc_() {
    if (isCurrentChild("見まわし")) {
        clearBoneControlLookAt(mActor);
    } else {
        const sead::Vector3f look_at_pos = mSoundPos;
        if (*mUseViewPointSimpleOffset_s)
            setBoneControlLookAtPosWithOffset(mActor, look_at_pos);
        else
            setBoneControlLookAtPos(mActor, look_at_pos);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回転")) {
            if (!selectChaseChild())
                setFailed();
        } else if (isCurrentChild("見まわし")) {
            selectChaseChild();
        } else if (getCurrentChild()->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    }

    if (getCurrentChild()->isChangeable() && !isCurrentChild("回転") &&
        !isCurrentChild("見まわし") && isEnemyForceTiredNoSightLOD(mActor)) {
        setFailed();
    }

    updateSoundPosOnGroundAsync();

    getCurrentChild()->setDynamicParam(mSoundPos, "TargetPos");
}

// NON_MATCHING: the compiler orders the copy of the target position and the surrounding loads
// differently; the computed sound position and timer are identical.
void ChaseSound::updateSoundPosOnGroundAsync() {
    if (isCurrentChild("回転")) {
        mSoundPos = *mTargetPos_d;
        mTimer.reset(0.0f);
        return;
    }

    const f32 dist = (*mTargetPos_d - mActor->getMtx().getTranslation()).length();
    if (dist < *mNearDist_s ||
        uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, mTargetPos_d, nullptr, -1)) {
        mSoundPos = *mTargetPos_d;
        mTimer.reset(0.0f);
        return;
    }

    if (!mRayCastRequest) {
        mRayCastRequest =
            ksys::phys::RayCastForRequest::allocRequest(nullptr, ksys::phys::GroundHit::HitAll);
        if (!mRayCastRequest)
            return;
    }

    if (mRayCastRequest->isRequestQueued())
        return;

    if (mTimer.value <= sead::Mathf::epsilon()) {
        uking::act::requestRaycastEntityGround(mRayCastRequest, mActor->getMtx().getTranslation(),
                                               *mTargetPos_d, 1, 1.6f);
    } else if (mRayCastRequest->isCasted()) {
        if (!mRayCastRequest->hasHit()) {
            mSoundPos = *mTargetPos_d;
        } else {
            mRayCastRequest->getHitPosition(&mSoundPos);

            sead::Vector3f end = mSoundPos;
            end.y -= 2.0f;
            if (!uking::act::raycastEntityGroundWithYOffset(mSoundPos, end, 1, &mSoundPos, nullptr,
                                                            nullptr, 0.0f)) {
                mSoundPos = *mTargetPos_d;
            }
        }

        const f32 to_target = (mSoundPos - *mTargetPos_d).length();
        f32 interval = static_cast<f32>(*mTargetUpdateIntervalMin_s) +
                       static_cast<f32>(*mTargetUpdateIntervalMax_s - *mTargetUpdateIntervalMin_s) *
                           (to_target - *mNearDist_s) / *mNearDist_s;
        interval = sead::Mathf::clampMax(interval, static_cast<f32>(*mTargetUpdateIntervalMax_s));
        mTimer.reset(interval);
    }

    mTimer.update();
}

// NON_MATCHING: the compiler loads the actor and sound position components in a different order
// before normalising the direction; the push direction and result are identical.
void ChaseSound::changeToFarChase() {
    if (!uking::act::raycastEntityGroundWithYOffset(mActor->getMtx().getTranslation(),
                                                    *mTargetPos_d, 1, &mSoundPos, nullptr, nullptr,
                                                    1.6f)) {
        mSoundPos = *mTargetPos_d;
    } else {
        // Push the sound position two units away from the actor, horizontally.
        sead::Vector3f dir = mSoundPos - mActor->getMtx().getTranslation();
        dir.y = 0.0f;
        dir.normalize();

        mSoundPos.x += dir.x * 2.0f;
        mSoundPos.y += dir.y * 2.0f;
        mSoundPos.z += dir.z * 2.0f;

        sead::Vector3f end = mSoundPos;
        end.y -= 2.0f;
        if (!uking::act::raycastEntityGroundWithYOffset(mSoundPos, end, 1, &mSoundPos, nullptr,
                                                        nullptr, 0.0f)) {
            mSoundPos = *mTargetPos_d;
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mSoundPos, "TargetPos", -1);
    changeChild("遠方追跡", &pack);
}

// NON_MATCHING: the compiler computes one parameter's address into a temporary earlier than the
// original; the parameter queries are identical.
void ChaseSound::loadParams_() {
    getStaticParam(&mTargetUpdateIntervalMin_s, "TargetUpdateIntervalMin");
    getStaticParam(&mTargetUpdateIntervalMax_s, "TargetUpdateIntervalMax");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mTurnDir_s, "TurnDir");
    getStaticParam(&mUseViewPointSimpleOffset_s, "UseViewPointSimpleOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
