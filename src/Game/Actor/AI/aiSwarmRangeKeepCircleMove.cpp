#include "Game/Actor/AI/aiSwarmRangeKeepCircleMove.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::act {

/// Projects the position down onto a navmesh face traversable by the given character type.
bool findNavMeshGroundBelowPos(sead::Vector3f* ground, const sead::Vector3f& pos, f32 distance,
                               ksys::phys::NavMeshCharacterType type);

}  // namespace uking::act

namespace uking::ai {

SwarmRangeKeepCircleMove::SwarmRangeKeepCircleMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwarmRangeKeepCircleMove::~SwarmRangeKeepCircleMove() = default;

bool SwarmRangeKeepCircleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

static sead::Vector3f getDirectionFromTarget(ksys::act::Actor* actor) {
    auto dir = actor->getMtx().getTranslation();
    dir -= *getEnemyTargetPos(actor);
    dir.normalize();
    return dir;
}

inline void SwarmRangeKeepCircleMove::resetCircleAngle() {
    const auto dir = getDirectionFromTarget(mActor);
    mCircleAngle = sead::Mathf::atan2(dir.x, dir.z);
}

inline void SwarmRangeKeepCircleMove::advanceCircleAngle() {
    const f32 speed = mCircleDirection * (*mSpeed_s / *mBaseDist_s);
    ksys::VFR::add(&mCircleAngle, speed);
    mCircleAngle = sead::Mathf::roundAngle(mCircleAngle);
}

inline void SwarmRangeKeepCircleMove::changeToMove() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mCirclePos, "TargetPos", -1);
    changeChild("移動", &pack);
}

void SwarmRangeKeepCircleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    resetCircleAngle();
    auto* actor = mActor;
    const auto dir = getDirectionFromTarget(actor);
    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.normalize();
    mCircleDirection = front.cross(dir).y >= 0.0f ? 1 : -1;
    updateCirclePos();
    changeToMove();
}

// NON_MATCHING: The projected position is copied back one component at a time instead of
// storing Z first and transferring X and Y together.
void SwarmRangeKeepCircleMove::updateCirclePos() {
    const auto* target = getEnemyTargetPos(mActor);
    auto dir = sead::Vector3f::ez;
    sead::rotateY(&dir, mCircleAngle);
    mCirclePos.setScaleAdd(*mBaseDist_s, dir, *target);

    constexpr f32 height = 3.85f;
    sead::Vector3f ground;
    auto pos = mCirclePos;
    pos.y += height;
    if (act::findNavMeshGroundBelowPos(&ground, pos, 5.0f,
                                       ksys::phys::NavMeshCharacterType::Enemy)) {
        ground.y += height;
        mCirclePos = ground;
    }
}

// NON_MATCHING: The compiler reloads the child's virtual dispatch data in each branch and
// keeps the circle position address live across the frame-delta calculation.
void SwarmRangeKeepCircleMove::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished()) {
            changeToMove();
        } else {
            // A blocked move starts a new arc in the opposite direction.
            resetCircleAngle();
            mCircleDirection = -mCircleDirection;
            advanceCircleAngle();
            updateCirclePos();
            changeToMove();
        }
        return;
    }

    // The running child is queried, but even an unchangeable child gets its target refreshed.
    child->isChangeable();
    const auto pos = mActor->getMtx().getTranslation();
    const sead::Vector2f diff(pos.x - mCirclePos.x, pos.z - mCirclePos.z);
    if (!(diff.squaredLength() > sead::Mathf::square(*mUpdateCircleMoveDistance_s)))
        advanceCircleAngle();
    updateCirclePos();
    getCurrentChild()->setDynamicParam(mCirclePos, "TargetPos");
}

void SwarmRangeKeepCircleMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwarmRangeKeepCircleMove::loadParams_() {
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mUpdateCircleMoveDistance_s, "UpdateCircleMoveDistance");
}

bool SwarmRangeKeepCircleMove::isFinished() const {
    return mFlags.isOn(Flag::Finished);
}

bool SwarmRangeKeepCircleMove::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!isChangeable())
        return false;

    const auto pos = mActor->getMtx().getTranslation();
    const auto& target = *getEnemyTargetPos(mActor);
    const sead::Vector2f diff(pos.x - target.x, pos.z - target.z);
    return diff.squaredLength() > sead::Mathf::square(*mOutDist_s + *mBaseDist_s);
}

}  // namespace uking::ai
