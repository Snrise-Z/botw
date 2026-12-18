#include "Game/Actor/Action/actionNavMeshSlippedWalk.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

NavMeshSlippedWalk::NavMeshSlippedWalk(const InitArg& arg) : NavMeshMoveBase(arg) {}

NavMeshSlippedWalk::~NavMeshSlippedWalk() = default;

bool NavMeshSlippedWalk::init_(sead::Heap* heap) {
    return NavMeshMoveBase::init_(heap);
}

void NavMeshSlippedWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMeshMoveBase::enter_(params);
}

void NavMeshSlippedWalk::leave_() {
    NavMeshMoveBase::leave_();
}

void NavMeshSlippedWalk::loadParams_() {
    NavMeshMoveBase::loadParams_();
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mASName_s, "ASName");
}

void NavMeshSlippedWalk::calc_() {
    NavMeshMoveBase::calc_();
}

void NavMeshSlippedWalk::playMoveAS() {
    playAS(mASName_s.cstr(), true, 0, 0, -1.0);
}

// NON_MATCHING: pure codegen; the matrix column and the navigation direction are kept in
// different temporaries, which changes the set of callee-saved registers that has to be preserved
// and the stack frame layout. Every value, call and branch is identical.
void NavMeshSlippedWalk::updateMoveSpeed() {
    auto* actor = mActor;

    auto* nav = actor->getNavMeshCharacter();
    if (!nav)
        return;

    sead::Vector3f forward = actor->getMtx().getBase(2);
    forward.normalize();

    sead::Vector3f dir;
    nav->mCS.lock();
    dir = nav->getSearchDirection();
    nav->mCS.unlock();
    dir.y = 0.0f;
    const f32 dir_length = dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, forward, dir, sead::Vector3f::ey);

    const f32 rot_spd = getRotSpd() * 2.0f;
    f32 speed = getSpeed();
    if (angle > rot_spd)
        speed *= 0.5f;
    speed = sead::Mathf::min(dir_length / 30.0f, speed);

    const sead::Vector3f target_dir = dir * speed;

    auto* cc = actor->getCharacterController();
    if (!cc)
        return;
    uking::ai::turnCharacterControllerTowardDir(cc, actor, &target_dir, *mAccRatio_s);
}

}  // namespace uking::action
