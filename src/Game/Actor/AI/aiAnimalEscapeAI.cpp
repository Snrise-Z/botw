#include "Game/Actor/AI/aiAnimalEscapeAI.h"

#include <cmath>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {

void getGoalPos(sead::Vector3f* goal, ksys::phys::NavMeshCharacter* nav_mesh) {
    nav_mesh->mCS.lock();
    goal->set(nav_mesh->getSearchGoalPos());
    nav_mesh->mCS.unlock();
}

bool isValidDirection(const sead::Vector3f& dir) {
    return !dir.isNan() && dir != sead::Vector3f(0.0f, 0.0f, 0.0f);
}

bool isClear(ksys::act::Actor* actor, const sead::Vector3f& pos, const sead::Vector3f& dir) {
    return act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, actor, pos + dir * 7.0f,
                                                           nullptr, -1);
}

}  // namespace

AnimalEscapeAI::AnimalEscapeAI(const InitArg& arg) : AnimalRndMove(arg) {}

AnimalEscapeAI::~AnimalEscapeAI() = default;

bool AnimalEscapeAI::init_(sead::Heap* heap) {
    return AnimalRndMove::init_(heap);
}

void AnimalEscapeAI::enter_(ksys::act::ai::InlineParamPack* params) {
    AnimalRndMove::enter_(params);
}

void AnimalEscapeAI::leave_() {
    AnimalRndMove::leave_();
}

void AnimalEscapeAI::loadParams_() {
    AnimalRndMove::loadParams_();
    getStaticParam(&mNumTimesAllowStuck_s, "NumTimesAllowStuck");
    getStaticParam(&mContinueDistance_s, "ContinueDistance");
    getStaticParam(&mShouldEscapeDistance_s, "ShouldEscapeDistance");
    getStaticParam(&mShouldEscapeDistanceRand_s, "ShouldEscapeDistanceRand");
    getStaticParam(&mPenaltyScale_s, "PenaltyScale");
    getStaticParam(&mNavMeshRadiusScale_s, "NavMeshRadiusScale");
    getStaticParam(&mFramesStuckOnTerrainAction_s, "FramesStuckOnTerrainAction");
    getStaticParam(&mIsSendGoalPos_s, "IsSendGoalPos");
    getStaticParam(&mIsUseBeforeAction_s, "IsUseBeforeAction");
    getStaticParam(&mIsDynamicallyOffsetNavChar_s, "IsDynamicallyOffsetNavChar");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

// NON_MATCHING: The compiler shares the bounding-box half extent between the two branches
// and reuses it for the clamp instead of recomputing both bounds.
void AnimalEscapeAI::updateNavCharOffsetFromSpeed() {
    if (!*mIsDynamicallyOffsetNavChar_s)
        return;
    auto* nav_mesh = mActor->getNavMeshCharacter();
    auto* controller = mActor->getCharacterController();
    if (!nav_mesh || !controller)
        return;

    const auto& bounds = mActor->getAabb();
    sead::Vector3f velocity;
    controller->getLinearVelocity(&velocity);
    const f32 speed = sead::Vector2f(velocity.x, velocity.z).length();
    // Use the live character's desired speed, not the pending request. setGoalDir ignores NaN.
    const f32 desired = nav_mesh->mCharacter->mDesiredSpeed;
    const f32 extent = bounds.getHalfSizeZ();
    const f32 offset = mIsStuckOnTerrain_a && *mIsStuckOnTerrain_a ?
                           -extent :
                           sead::lerp(0.0f, extent, speed / desired);
    nav_mesh->setGoalDir({0.0f, 0.0f, sead::Mathf::clamp(offset, -extent, extent)});
}

void AnimalEscapeAI::changeToEscape() {
    sead::Vector3f goal;
    if (!*mIsSendGoalPos_s) {
        goal.set(NAN, NAN, NAN);
    } else if (hasPathToGoal()) {
        getGoalPos(&goal, mActor->getNavMeshCharacter());
    } else {
        const auto pos = mActor->getMtx().getTranslation();
        auto dir = pos - *mTargetPos_d;
        const f32 distance = mEscapeDistance;
        const f32 length = dir.length();
        if (length > 0.0f)
            dir *= distance / length;
        goal = pos + dir;
    }
    ksys::act::ai::InlineParamPack params;
    params.addVec3(goal, "TargetPos", -1);
    addEscapeChildParams(&params);
    changeChild("逃走", &params);
}

// NON_MATCHING: The compiler groups hit-position stores and exchanges the stack slots
// for HitPos and TargetPos.
void AnimalEscapeAI::changeToStuckInTerrainChild() {
    ksys::act::ai::InlineParamPack params;
    const auto& mtx = mActor->getMtx();
    const f32 extent = mActor->getAabb().getHalfSizeZ();
    const auto pos = mtx.getTranslation();
    const auto hit = mtx.getBase(2) * extent + pos;
    sead::Vector3f goal;
    getGoalPos(&goal, mActor->getNavMeshCharacter());
    params.addVec3(goal, "TargetPos", -1);
    params.addVec3(hit, "HitPos", -1);
    changeChild("地形嵌り", &params);
}

// NON_MATCHING: The compiler allocates different stack slots for the probe directions and
// schedules the second line-of-sight call's arguments earlier.
bool AnimalEscapeAI::tryStartEscape() {
    if (!*mIsUseBeforeAction_s || mStartedPreEscape || !hasPathToGoal())
        return false;
    auto* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh)
        return false;

    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f goal;
    getGoalPos(&goal, nav_mesh);
    auto dir = goal - pos;
    dir.y = 0.0f;
    dir.normalize();
    const auto forward = mActor->getMtx().getBase(2);
    if (isClear(mActor, pos, forward))
        return false;
    if (isClear(mActor, pos, dir)) {
        if (!(forward.dot(dir) < 0.8660254f))
            return false;
        changeToPreEscape(dir);
    } else {
        sead::Vector3f side;
        if (findClearSideEscapeDir(&side))
            changeToPreEscape(side);
        else
            changeToPreEscape(*mTargetPos_d - pos);
    }
    mStartedPreEscape = true;
    return true;
}

// NON_MATCHING: The compiler moves the zero-direction check after the NaN branches and
// shares the stores of the rideable's direction and zero vector.
bool AnimalEscapeAI::requestMoveInDir(const sead::Vector3f* dir) {
    auto* rideable = mActor->getRideableUnchecked();
    const auto pos = mActor->getMtx().getTranslation();
    auto direction = pos - *mTargetPos_d;
    if (isValidDirection(mInitialGoal)) {
        if (rideable) {
            direction = mInitialGoal - pos;
            direction.normalize();
            rideable->mMoveTargetPos = direction;
        }
        mActor->getNavMeshCharacter()->setGoalPos(mInitialGoal);
        mInitialGoal.set(0.0f, 0.0f, 0.0f);
        return true;
    }
    if (dir && isValidDirection(*dir))
        direction = *dir;
    if (rideable) {
        direction.normalize();
        if (isValidDirection(direction))
            rideable->mMoveTargetPos = direction;
        else
            rideable->mMoveTargetPos = sead::Vector3f::zero;
    }
    return AnimalRndMove::requestMoveInDir(&direction);
}

// NON_MATCHING: The compiler splits the NaN and zero checks into separate blocks and
// lays out the rigid body position and child parameter at different stack offsets.
void AnimalEscapeAI::changeToPreEscape(const sead::Vector3f& dir) {
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }
    sead::Vector3f direction(dir.x, 0.0f, dir.z);
    direction.normalize();
    if (!isValidDirection(direction))
        direction = controller->mVelocity;
    sead::Vector3f pos;
    controller->getCurrentRigidBodyPosition(&pos);
    const auto target = direction * 5.0f + pos;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target, "TargetPos", -1);
    changeChild("逃走前", &params);
}

// NON_MATCHING: The compiler branches on the single random choice rather than selecting
// each signed component and keeps both candidate directions in registers.
bool AnimalEscapeAI::findClearSideEscapeDir(sead::Vector3f* out) const {
    const auto pos = mActor->getMtx().getTranslation();
    auto right = mActor->getMtx().getBase(0);
    right.y = 0.0f;
    right.normalize();
    const bool right_first = sead::GlobalRandom::instance()->getU32(100) < 50;
    auto side = right_first ? right : -right;
    if (!isClear(mActor, pos, side)) {
        side = right_first ? -right : right;
        if (!isClear(mActor, pos, side))
            return false;
    }
    if (out)
        *out = side;
    return true;
}

bool AnimalEscapeAI::isInEscapeStartChild() {
    return isCurrentChild("逃走前");
}

void AnimalEscapeAI::addEscapeChildParams(ksys::act::ai::InlineParamPack* params) {}

}  // namespace uking::ai
