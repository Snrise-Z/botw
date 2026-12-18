#include "Game/Actor/AI/aiViewWaitRiskAvoid.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ViewWaitRiskAvoid::ViewWaitRiskAvoid(const InitArg& arg) : ViewWait(arg) {}

ViewWaitRiskAvoid::~ViewWaitRiskAvoid() = default;

bool ViewWaitRiskAvoid::init_(sead::Heap* heap) {
    return ViewWait::init_(heap);
}

void ViewWaitRiskAvoid::enter_(ksys::act::ai::InlineParamPack* params) {
    ViewWait::enter_(params);
}

void ViewWaitRiskAvoid::leave_() {
    ViewWait::leave_();
}

void ViewWaitRiskAvoid::loadParams_() {
    ViewWait::loadParams_();
    getStaticParam(&mAvoidFrame_s, "AvoidFrame");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mSpaceAngle_s, "SpaceAngle");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
}

bool ViewWaitRiskAvoid::handleStateTransition() {
    if (checkRiskAvoid()) {
        mAvoidTimer.reset(static_cast<f32>(*mAvoidFrame_s));
        return true;
    }

    if (isCurrentChild("横移動回避") || isCurrentChild("後ずさり回避")) {
        mAvoidTimer.update();
        if (mAvoidTimer.value <= sead::Mathf::epsilon()) {
            changeToWait();
            return true;
        }
    }

    return ViewWait::handleStateTransition();
}

void ViewWaitRiskAvoid::changeToBackStepAvoid() {
    mIsWaitingToTurn = false;

    if (isCurrentChild("後ずさり回避")) {
        getCurrentChild()->setDynamicParam(*getTargetPos(), "TargetPos");
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getTargetPos(), "TargetPos", -1);
    changeChild("後ずさり回避", &pack);
}

void ViewWaitRiskAvoid::changeToSideMoveAvoid(s8 rot_dir) {
    mIsWaitingToTurn = false;

    if (isCurrentChild("横移動回避")) {
        getCurrentChild()->setDynamicParam(*getTargetPos(), "TargetPos");
        getCurrentChild()->setDynamicParam(static_cast<int>(rot_dir), "RotDir");
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getTargetPos(), "TargetPos", -1);
    pack.addInt(rot_dir, "RotDir", -1);
    changeChild("横移動回避", &pack);
}

void ViewWaitRiskAvoid::calc_() {
    ViewWait::calc_();
}

// NON_MATCHING: pure codegen difference. Which of the two position temporaries ends up on the
// stack differs (the original spills the enemy target position and keeps the actor position in
// registers), several independent loads and moves are scheduled differently, and the blocks at
// the end of the function are laid out in a different order; the values and behaviour are
// identical.
bool ViewWaitRiskAvoid::checkRiskAvoid() {
    const sead::Vector3f actor_pos(mActor->getMtx()(0, 3), mActor->getMtx()(1, 3),
                                   mActor->getMtx()(2, 3));
    const sead::Vector3f target_pos = *getEnemyTargetPos(mActor);
    sead::Vector3f dir = target_pos;
    dir.y = 0.0f;
    dir.x -= actor_pos.x;
    dir.z -= actor_pos.z;
    const f32 target_dist = dir.normalize();

    sead::Vector3f risk_pos;
    if (getRiskSourcePos(&risk_pos)) {
        // The element is in front of the actor: back off from it.
        if (isPosInFrontAngle(risk_pos)) {
            changeToBackStepAvoid();
            return true;
        }

        // The element is beside the actor: step to the side away from it.
        const sead::Vector3f& target = *getEnemyTargetPos(mActor);
        sead::Vector3f to_target(target.x - risk_pos.x, 0.0f, target.z - risk_pos.z);
        to_target.normalize();
        changeToSideMoveAvoid(to_target.cross(dir).y < 0.0f ? -1 : 1);
        return true;
    }

    if (*mSpaceAngle_s <= 0.0f)
        return false;

    // Add up the angles of the awareness sources that are close to the enemy target.
    f32 avoid_angle = 0.0f;
    auto* awareness = mActor->getAwareness();

    for (s32 i = 0; i < 5; ++i) {
        auto* sensor = awareness->mSenseSensor;
        if (!sensor)
            break;
        if (sensor->getSourcePool().getNumSources() <= i)
            break;
        auto* source = sensor->getSourcePool().getSource(i);
        if (!source)
            break;
        adjustRiskAvoidAngle(avoid_angle, dir, source->getMtx(), false, 4.0f, target_dist);
    }

    for (s32 i = 0; i < 10; ++i) {
        auto& pool = awareness->getSourcePool();
        if (pool.getNumSources() <= i)
            break;
        auto* source = pool.getSource(i);
        if (!source)
            break;
        if (!ksys::act::isEnemyProfile(&source->getTargetLink()))
            break;
        adjustRiskAvoidAngle(avoid_angle, dir, source->getMtx(), false, 2.0f, target_dist);
    }

    if (sead::Mathf::abs(avoid_angle) < 0.7f)
        return false;

    // The sources are mostly on one side: step to the other side of the enemy target.
    const s32 rot_dir = avoid_angle > 0.0f ? -1 : 1;
    sead::Vector3f side_dir(-(target_pos.z - actor_pos.z), 0.0f, target_pos.x - actor_pos.x);
    side_dir.normalize();
    const sead::Vector3f step_pos =
        actor_pos + side_dir * static_cast<f32>(rot_dir) * *mSpaceDist_s;
    if (!uking::act::checkNavMeshLineOfSightFromActorToPosMaybe(-1.0f, -1.0f, mActor, step_pos,
                                                                nullptr, -1))
        return false;

    changeToSideMoveAvoid(static_cast<s8>(rot_dir));
    return true;
}

// NON_MATCHING: pure codegen difference. The normalized front direction is carried in
// general-purpose registers instead of floating-point ones and the position loads are issued in
// a different order; the values and result are identical.
bool ViewWaitRiskAvoid::isPosInFrontAngle(const sead::Vector3f& pos) {
    sead::Vector3f to_pos(pos.x - mActor->getMtx()(0, 3), 0.0f, pos.z - mActor->getMtx()(2, 3));
    to_pos.normalize();

    sead::Vector3f front_dir(mActor->getMtx()(0, 2), 0.0f, mActor->getMtx()(2, 2));
    front_dir.normalize();

    const f32 dot = to_pos.dot(front_dir);
    const f32 angle = sead::Mathf::atan2(to_pos.cross(front_dir).length(), dot);
    return angle < *mFrontAngle_s;
}

// NON_MATCHING: pure codegen difference. The actor and target positions are held in different
// registers and the independent loads and argument moves of the prologue are scheduled
// differently; the values and result are identical.
void ViewWaitRiskAvoid::adjustRiskAvoidAngle(f32& angle, const sead::Vector3f& dir,
                                             const sead::Matrix34f& mtx, bool force, f32 delta,
                                             f32 max_dist) {
    const sead::Vector3f source_pos(mtx(0, 3), 0.0f, mtx(2, 3));
    const sead::Vector3f& target_pos = *getEnemyTargetPos(mActor);
    sead::Vector3f to_target(target_pos.x - source_pos.x, 0.0f, target_pos.z - source_pos.z);
    const f32 dist = to_target.normalize();

    if (!force && dist > max_dist + 1.0f)
        return;

    const f32 source_angle =
        sead::Mathf::acos(sead::Mathf::clamp(to_target.dot(dir), -0.999f, 0.999f));
    const f32 space_angle = *mSpaceAngle_s;

    if (to_target.cross(dir).y < 0.0f) {
        if (source_angle > space_angle)
            angle += sead::Mathf::clamp(1.0f - 3.0f * (source_angle - space_angle) / space_angle,
                                        0.0f, 1.0f) *
                     delta;
        else
            angle += delta;
    } else {
        if (source_angle > space_angle)
            angle -= sead::Mathf::clamp(1.0f - 3.0f * (source_angle - space_angle) / space_angle,
                                        0.0f, 1.0f) *
                     delta;
        else
            angle -= delta;
    }
}

}  // namespace uking::ai
