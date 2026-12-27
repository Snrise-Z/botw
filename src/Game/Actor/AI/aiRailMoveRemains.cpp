#include "Game/Actor/AI/aiRailMoveRemains.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actRemains.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

namespace {

constexpr f32 cSampleStep = 0.1f;

// On a closed rail the final segment leads from the last point back to the first.
inline f32 adjustProgress(const ksys::map::Rail* rail, f32 progress) {
    if (!rail || rail->getNumPoints() < 1)
        return 0.0f;

    const bool closed = rail->isClosed();
    const f32 count = rail->getNumPoints();
    if (!closed)
        return sead::Mathf::clamp(progress, 0.0f, sead::Mathf::max(count - 1.0f, 0.0f));

    const f32 length = sead::Mathf::max(count - sead::Mathf::epsilon(), 0.0f);
    if (progress < 0.0f) {
        do {
            progress += length;
        } while (progress < 0.0f);
    } else {
        while (progress > length)
            progress -= length;
    }
    return progress;
}

inline bool isProgressInRange(const ksys::map::Rail* rail, f32 progress) {
    const bool closed = rail->isClosed();
    const s32 count = rail->getNumPoints();
    const f32 end = closed ? count - sead::Mathf::epsilon() : count - 1;
    const f32 last = sead::Mathf::max(end, 0.0f);
    return !(progress < 0.0f || progress > last);
}

}  // namespace

RailMoveRemains::RailMoveRemains(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RailMoveRemains::~RailMoveRemains() = default;

bool RailMoveRemains::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: The original also queries isClosed and getNumPoints immediately before sampling.
// Both are read-only accessors and neither result is used to compute the initial progress.
void RailMoveRemains::enter_(ksys::act::ai::InlineParamPack* params) {
    mRailMover = getRailMover();
    if (!mRailMover) {
        setFailed();
        return;
    }
    auto* rail = getRail();
    if (!rail) {
        changeToStop();
        return;
    }

    // A negative initial progress keeps a previous move on the same rail.
    f32 progress = getInitPosByRailRatio();
    if (!(progress < 0.0f && rail == mRailMover->getRail())) {
        if (progress < 0.0f) {
            sead::Vector3f pos;
            mActor->getMtx().getTranslation(pos);
            progress = rail->getNearestProgress(pos, cSampleStep, -0.0f, false);
        }
        sead::Vector3f pos;
        if (!calcRailPosAndDir(rail, progress, &pos, &mFrontDir)) {
            setFailed();
            return;
        }
        mRailMover->setRail(rail, progress);
        mRailMover->setDirection(1);
        setActorTransform(pos, mFrontDir);
    }

    if (shouldPause())
        changeToPause();
    else
        changeToMove();
}

// NON_MATCHING: The compiler merges normalization of the endpoint fallback with the other
// directions and arranges the NaN checks differently. The maxima use the numeric variant,
// which gives the same limits for the finite point counts.
bool RailMoveRemains::calcRailPosAndDir(const ksys::map::Rail* rail, f32 progress,
                                        sead::Vector3f* pos, sead::Vector3f* front_dir) const {
    if (!rail || rail->getNumPoints() < 2)
        return false;

    progress = adjustProgress(rail, progress);
    rail->calcTranslate(pos, progress);
    const f32 next = progress + cSampleStep;
    sead::Vector3f dir;
    if (rail->isClosed() || isProgressInRange(rail, next)) {
        dir = rail->calcTranslate(adjustProgress(rail, next)) - *pos;
    } else if (isProgressInRange(rail, progress - cSampleStep)) {
        dir = *pos - rail->calcTranslate(progress - cSampleStep);
    } else {
        const auto start = rail->calcTranslate(0.0f);
        dir = rail->calcTranslate(rail->getNumPoints() - 1) - start;
    }
    dir.normalize();
    front_dir->set(dir);
    if (dir.isNan() || dir == sead::Vector3f(0.0f, 0.0f, 0.0f)) {
        *front_dir = mActor->getMtx().getBase(2);
        return false;
    }
    return true;
}

void RailMoveRemains::calc_() {
    if (!mRailMover->getRail() || isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (isCurrentChild("移動")) {
        updateRailMove();
        sead::Vector3f pos;
        getCurrentRailPos(&pos);
        child->setDynamicParam(pos, "TargetPos");
        child->setDynamicParam(mFrontDir, "TargetFrontDir");
    }

    if (isCurrentChild("移動") && shouldPause()) {
        changeToPause();
    } else if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            const s32 point = s32(mRailMover->getProgress());
            if (point != s32(mRailMover->getStartProgress()) &&
                mRailMover->getRail()->getPointWaitFrame(point) > 0.0f)
                changeToStop();
            else
                changeToMove();
        } else if (isCurrentChild("停止")) {
            changeToMove();
        } else if (isCurrentChild("再稼働")) {
            changeToMove();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("停止"))
            changeToMove();
        else if (isCurrentChild("一時停止") && shouldResume())
            changeToReactivate();
    }
}

void RailMoveRemains::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RailMoveRemains::loadParams_() {
    getStaticParam(&mReactivateTime_s, "ReactivateTime");
    getStaticParam(&mFrontCheckMinDist_s, "FrontCheckMinDist");
    getStaticParam(&mFrontDirUpdateInterval_s, "FrontDirUpdateInterval");
    getStaticParam(&mSpeedScale_s, "SpeedScale");
    getStaticParam(&mInitPosByRailRatio_s, "InitPosByRailRatio");
}

// Unlike RailMoveObject, this AI acquires its mover and rail on entry, not on parameter updates.
void RailMoveRemains::applyParams() {}

bool RailMoveRemains::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!ksys::act::ai::Ai::reenter_(other, true))
        return false;
    auto* previous = sead::DynamicCast<RailMoveRemains>(other);
    if (!previous)
        return false;

    mRailMover = getRailMover();
    mRailMover->copyState(*previous->mRailMover);
    mFrontDir = previous->mFrontDir;
    mFrontDirUpdateTimer.reset(-1.0f);
    return true;
}

ksys::map::Rail* RailMoveRemains::getRail() {
    return mActor->getRail(0);
}

void RailMoveRemains::changeToPause() {
    sead::Vector3f pos;
    if (mRailMover->hasRail())
        pos = mRailMover->getCurrentPosition();
    else
        mActor->getMtx().getTranslation(pos);

    ksys::act::ai::InlineParamPack params;
    params.addFloat(*mReactivateTime_s, "DynStopTime", -1);
    params.addVec3(pos, "DynStopPos", -1);
    changeChild("一時停止", &params);
}

void RailMoveRemains::changeToStop() {
    ksys::act::ai::InlineParamPack params;
    sead::Vector3f pos;
    const auto* rail = mRailMover->getRail();
    mActor->getMtx().getTranslation(pos);
    const f32 wait =
        rail ? rail->getPointWaitFrame(s32(mRailMover->getStartProgress())) : 999999.0f;
    params.addFloat(wait, "DynStopTime", -1);
    params.addVec3(pos, "DynStopPos", -1);
    changeChild("停止", &params);
}

void RailMoveRemains::changeToMove() {
    mFrontDirUpdateTimer.reset(-1.0f);
    mActor->getMtx().getBase(mFrontDir, 2);
    mFrontDir.normalize();
    updateRailMove();

    ksys::act::ai::InlineParamPack params;
    sead::Vector3f pos;
    getCurrentRailPos(&pos);
    const f32 speed = getMoveSpeed();
    params.addVec3(pos, "TargetPos", -1);
    params.addVec3(mFrontDir, "TargetFrontDir", -1);
    params.addFloat(speed, "TargetSpeed", -1);
    changeChild("移動", &params);
}

void RailMoveRemains::changeToReactivate() {
    changeChild("再稼働");
}

bool RailMoveRemains::shouldPause() {
    return false;
}

bool RailMoveRemains::shouldResume() {
    return true;
}

f32 RailMoveRemains::getSpeedScale() {
    return *mSpeedScale_s;
}

f32 RailMoveRemains::getInitPosByRailRatio() {
    return *mInitPosByRailRatio_s;
}

f32 RailMoveRemains::getMoveSpeed() {
    const auto* rail = mRailMover->getRail();
    if (!rail)
        return 0.0f;
    return rail->getPointMoveSpeed(s32(mRailMover->getStartProgress())) * getSpeedScale();
}

// NON_MATCHING: The mover pointer load is shared across both look-ahead branches and the
// step uses a different temporary. Both maximum variants agree for finite point counts.
void RailMoveRemains::updateRailMove() {
    if (!mRailMover->getRail())
        return;
    const f32 distance = getMoveSpeed() * ksys::VFR::instance()->getDeltaFrame();
    if (distance < 0.01f)
        return;

    mRailMover->advance(distance);
    if (!(mFrontDirUpdateTimer.value <= sead::Mathf::epsilon())) {
        mFrontDirUpdateTimer.update();
        return;
    }

    // Sample farther ahead than the actual step when the beast is moving slowly.
    sead::Vector3f dir;
    if (distance < *mFrontCheckMinDist_s) {
        const f32 start = mRailMover->getStartProgress();
        f32 step = cSampleStep;
        if (distance > 0.01f)
            step = *mFrontCheckMinDist_s * (mRailMover->getProgress() - start) / distance;
        const f32 progress = adjustProgress(mRailMover->getRail(), start + step);
        mRailMover->getRail()->calcTranslate(&dir, progress);
    } else {
        dir = mRailMover->getCurrentPosition();
    }
    dir -= mRailMover->getPosition();
    dir.normalize();
    mFrontDir = dir;
    mFrontDirUpdateTimer.reset(*mFrontDirUpdateInterval_s);
}

ksys::map::RailMover* RailMoveRemains::getRailMover() {
    const auto* remains = static_cast<act::Remains*>(mActor);
    return remains ? remains->mRailMover : nullptr;
}

void RailMoveRemains::setActorTransform(const sead::Vector3f& pos,
                                        const sead::Vector3f& front_dir) {
    auto up = sead::Vector3f::ey;
    auto front = front_dir;
    front.normalize();
    auto right = up.cross(front);
    right.normalize();
    up.setCross(front, right);
    up.normalize();

    sead::Matrix34f mtx;
    mtx.setBase(0, right);
    mtx.setBase(1, up);
    mtx.setBase(2, front);
    mtx.setTranslation(pos);
    if (auto* controller = mActor->getCharacterController())
        controller->setMtxForWarp(mtx);
    else if (auto* body = mActor->getMainBody())
        body->setTransform(mtx);
    mActor->actorPhysicsSetFlag2();
}

void RailMoveRemains::getCurrentRailPos(sead::Vector3f* pos) {
    if (pos)
        pos->set(mRailMover->getCurrentPosition());
}

}  // namespace uking::ai
