#include "Game/Actor/AI/aiNavViewMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

NavViewMove::NavViewMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NavViewMove::~NavViewMove() = default;

bool NavViewMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NavViewMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isNavMoveDirWithinSubsAngleMaybe()) {
        mIsWaitingToTurn = false;

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("移動", &pack);
    } else {
        changeToSpin();
    }
}

// NON_MATCHING: the compiler shares the scaling of the direction and the addition of the
// actor's translation between the two branches instead of computing them per branch, and it
// keeps the direction in floating-point registers instead of general-purpose ones; the
// resulting target is identical.
void NavViewMove::changeToSpin() {
    mIsWaitingToTurn = false;

    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f target;
    if (auto* nav_mesh = mActor->getNavMeshCharacter()) {
        nav_mesh->mCS.lock();
        const sead::Vector3f pos = nav_mesh->getPosition();
        nav_mesh->mCS.unlock();
        target = mActor->getMtx().getTranslation() + pos * 5.0f;
    } else {
        sead::Vector3f dir = mActor->getMtx().getBase(2);
        dir.normalize();
        target = mActor->getMtx().getTranslation() + dir;
    }

    pack.addVec3(target, "TargetPos", -1);
    changeChild("回転", &pack);
}

// NON_MATCHING: the gravity vector's components are negated before the length is computed rather
// than after, some loads and stores are paired differently, and the direction is kept in
// general-purpose registers instead of floating-point ones; the computed values are identical.
bool NavViewMove::isNavMoveDirWithinSubsAngleMaybe() {
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return true;

    sead::Vector3f up_dir;
    uking::act::getActorGravity(&up_dir, mActor);
    up_dir = -up_dir;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::ey;

    sead::Vector3f dir;
    nav_mesh->mCS.lock();
    dir = nav_mesh->getPosition();
    nav_mesh->mCS.unlock();
    ksys::util::projectOnPlane(&dir, dir, up_dir);
    dir.normalize();

    sead::Vector3f front_dir = mActor->getMtx().getBase(2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up_dir);
    front_dir.normalize();

    return front_dir.dot(dir) >= sead::Mathf::cos(*mSubsAngle_s);
}

// NON_MATCHING: the compiler shares the scaling of the direction and the addition of the
// actor's translation between the two branches, keeps the direction in general-purpose
// registers instead of floating-point ones, stores the two equal timer values separately
// instead of with a paired store, and schedules the parameter string setup differently;
// the behaviour is identical.
void NavViewMove::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
        } else if (isCurrentChild("回転")) {
            mIsWaitingToTurn = false;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("移動", &pack);
            return;
        }
    } else if (child->isChangeable() && isCurrentChild("移動") && mIsWaitingToTurn &&
               mTimer.value <= sead::Mathf::epsilon()) {
        changeToSpin();
        return;
    }

    if (isCurrentChild("移動")) {
        if (!*mCheckOnce_s) {
            if (isNavMoveDirWithinSubsAngleMaybe()) {
                mIsWaitingToTurn = false;
            } else if (mIsWaitingToTurn) {
                mTimer.update();
            } else {
                mIsWaitingToTurn = true;
                const s32 wait_time = sead::GlobalRandom::instance()->getU32(3) + 4;
                mTimer.reset(wait_time);
            }
        }

        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    } else {
        sead::Vector3f target;
        if (auto* nav_mesh = mActor->getNavMeshCharacter()) {
            nav_mesh->mCS.lock();
            const sead::Vector3f pos = nav_mesh->getPosition();
            nav_mesh->mCS.unlock();
            target = mActor->getMtx().getTranslation() + pos * 5.0f;
        } else {
            sead::Vector3f dir = mActor->getMtx().getBase(2);
            dir.normalize();
            target = mActor->getMtx().getTranslation() + dir;
        }

        getCurrentChild()->setDynamicParam(target, "TargetPos");
    }
}

bool NavViewMove::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool NavViewMove::isFailed() const {
    return getCurrentChild()->isFailed();
}

void NavViewMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NavViewMove::loadParams_() {
    getStaticParam(&mSubsAngle_s, "SubsAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
