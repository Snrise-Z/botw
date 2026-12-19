#include "Game/Actor/AI/aiAnimalBattleMoveLeave.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

// Angle between the direction from the target towards the animal and the direction the animal
// leaves to.
constexpr f32 cLeaveAngle = 2.35619449f;  // 3 * pi / 4

// Distance from the target position the animal leaves to.
constexpr f32 cLeaveDistance = 5.0f;

// How long the chosen leave position is kept before searching for a new one. It is also how long
// the animal waits before circling again after it failed to find a reachable leave position.
constexpr f32 cLeavePosHoldTime = 70.0f;

// How long the animal moves towards the position it just found before circling around the target.
constexpr f32 cMoveTime = 10.0f;

// How far in front of the animal the position it moves towards is placed.
constexpr f32 cMoveDistCoeff = 3.0f;

// Number of circling attempts after which the action gives up.
constexpr s32 cMaxCirclingCount = 3;

// The leave position is retried once a little closer to the target and once a little further
// away from it.
constexpr f32 cNearRetryScale = 0.9f;
constexpr f32 cFarRetryScale = 1.6f;

// The tolerance and the maximum height difference of the nav mesh query that checks whether the
// animal can keep moving in front of itself.
constexpr f32 cMoveTolerance = 1.0f;
constexpr f32 cMoveHeightDiff = 2.0f;

}  // namespace

AnimalBattleMoveLeave::AnimalBattleMoveLeave(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalBattleMoveLeave::~AnimalBattleMoveLeave() = default;

bool AnimalBattleMoveLeave::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the logic is identical; the compiler merges two neighbouring member pointer loads
// into a single doubleword load and loads the forward distance before building the forward
// direction instead of after it.
void AnimalBattleMoveLeave::enter_(ksys::act::ai::InlineParamPack* params) {
    mLeavePosTimer.reset(-1.0f, 0.0f);
    mLeavePos = *mTargetPos_d;
    mCirclingTimer.reset(-1.0f, 0.0f);
    mCirclingCount = 0;

    if (uking::act::checkNavMeshLineOfSightAlongDir(
            *mCheckForwardDist_s, mActor, mActor->getMtx().getBase(2), nullptr, 1, nullptr)) {
        changeToCircling();
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mLeavePos, "TargetPos", -1);
    changeChild("移動", &pack);
}

void AnimalBattleMoveLeave::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalBattleMoveLeave::loadParams_() {
    getStaticParam(&mCheckForwardDist_s, "CheckForwardDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the logic is identical; the compiler reorders the loads of the position and of
// the forward distance around the length computation and assigns the floating-point registers
// differently.
void AnimalBattleMoveLeave::changeToCircling() {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    const f32 dist = *mCheckForwardDist_s;

    // Leave backwards, i.e. away from the direction the animal faces.
    sead::Vector3f back = -mActor->getMtx().getBase(2);
    const f32 len = back.length();
    if (len > 0.0f)
        back *= cMoveDistCoeff * dist / len;
    mLeavePos = pos + back;

    mLeavePosTimer.reset(cLeavePosHoldTime);
    mCirclingTimer.reset(-1.0f, 0.0f);
    ++mCirclingCount;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mLeavePos, "TargetPos", -1);
    changeChild("旋回", &pack);
}

// NON_MATCHING: the logic is identical; the compiler schedules the loads of the position, target
// and forward direction in a different order, assigns the floating-point registers of the
// rotation differently and resets the leave timer before branching on the last position check
// instead of in the shared tail after it.
sead::Vector3f AnimalBattleMoveLeave::findReachableLeavePos() {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();

    // Direction towards the target, restricted to the horizontal plane.
    sead::Vector3f to_target{(*mTargetPos_d).x - pos.x, 0.0f, (*mTargetPos_d).z - pos.z};
    to_target.normalize();

    sead::Vector3f forward = mActor->getMtx().getBase(2);
    forward.normalize();

    // Pick the side the animal leaves to depending on which side of the direction it faces the
    // target is on.
    const f32 side = forward.z * to_target.x - forward.x * to_target.z;
    const f32 angle = side >= 0.0f ? cLeaveAngle : -cLeaveAngle;

    sead::Matrix33f rotation;
    rotation.makeR(sead::Vector3f(0.0f, angle, 0.0f));

    // The animal leaves to a position on the other side of the target; the direction from the
    // target towards the animal is rotated away from the side the target is on.
    sead::Vector3f offset = rotation * (-to_target);
    offset.normalize();
    offset *= cLeaveDistance;

    sead::Vector3f candidate = *mTargetPos_d + offset;

    // The position the nav mesh query reaches is not used.
    sead::Vector3f hit;
    if (uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, mActor, candidate,
                                                               &hit, -1))
        return candidate;

    // The candidate is out of reach; try a little closer to the target, then a little further
    // away from it. The position is moved one unit away from the animal so that the nav mesh
    // query is not done on the very edge of the reachable area.
    candidate = *mTargetPos_d + offset * cNearRetryScale;
    sead::Vector3f dir = candidate - pos;
    dir.normalize();
    if (uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, mActor,
                                                               candidate + dir, &hit, -1)) {
        mLeavePosTimer.reset(cLeavePosHoldTime);
        return candidate;
    }

    candidate = *mTargetPos_d + offset * cFarRetryScale;
    dir = candidate - pos;
    dir.normalize();
    if (uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, mActor,
                                                               candidate + dir, &hit, -1)) {
        mLeavePosTimer.reset(cLeavePosHoldTime);
        return candidate;
    }

    // Nothing reachable was found; leave towards the target itself.
    mLeavePosTimer.reset(cLeavePosHoldTime);
    return *mTargetPos_d;
}

// NON_MATCHING: the logic is identical and every block is the same; the compiler assigns
// different stack slots to the temporaries (positions, parameter packs and strings), addresses
// some of them through the frame pointer instead of the stack pointer, and schedules the loads of
// the forward distance and of the forward direction around the nav mesh queries differently.
void AnimalBattleMoveLeave::calc_() {
    if (!isCurrentChild("旋回") && mLeavePosTimer.value <= sead::Mathf::epsilon() &&
        mCirclingTimer.value <= sead::Mathf::epsilon()) {
        mLeavePos = findReachableLeavePos();
    } else {
        mLeavePosTimer.update();
        if (mLeavePosTimer.value <= sead::Mathf::epsilon())
            mLeavePosTimer.reset(-1.0f, 0.0f);
    }

    getCurrentChild()->setDynamicParam(mLeavePos, "TargetPos");

    mCirclingTimer.update();
    if (mCirclingTimer.value <= sead::Mathf::epsilon())
        mCirclingTimer.reset(-1.0f, 0.0f);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (uking::act::checkNavMeshLineOfSightAlongDir(
                *mCheckForwardDist_s, mActor, mActor->getMtx().getBase(2), nullptr, 1, nullptr)) {
            const sead::Vector3f from = mActor->getMtx().getTranslation();
            const sead::Vector3f to = from + mActor->getMtx().getBase(2) * cMoveDistCoeff;
            if (uking::act::checkNavMeshLineOfSightPosToPosWithTolerance(
                    from, to, nullptr, cMoveTolerance, cMoveHeightDiff)) {
                // The animal can keep moving for a bit before it has to circle around the target.
                mCirclingTimer.reset(cMoveTime);
                mLeavePos = to;
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(mLeavePos, "TargetPos", -1);
                changeChild("移動", &pack);
            } else if (mCirclingCount >= cMaxCirclingCount) {
                setFailed();
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(mLeavePos, "TargetPos", -1);
                changeChild("移動", &pack);
            } else {
                changeToCircling();
            }
        } else if (isCurrentChild("旋回")) {
            // The way ahead is blocked while the animal circles around the target, so go back to
            // moving to the leave position.
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mLeavePos, "TargetPos", -1);
            changeChild("移動", &pack);
        } else {
            // The way ahead is blocked; the action has done its job once the move child finished.
            if (child->isFinished())
                setFinished();
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mLeavePos, "TargetPos", -1);
            changeChild("移動", &pack);
        }
    } else if (child->isChangeable() && !isCurrentChild("旋回")) {
        // Switch to circling once the move timer has run out and the way ahead is free.
        if (mCirclingTimer.value <= sead::Mathf::epsilon() &&
            uking::act::checkNavMeshLineOfSightAlongDir(
                *mCheckForwardDist_s, mActor, mActor->getMtx().getBase(2), nullptr, 1, nullptr))
            changeToCircling();
    }
}

}  // namespace uking::ai
