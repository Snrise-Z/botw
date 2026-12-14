#include "Game/Actor/Action/actionMoveToTargetDir.h"

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

MoveToTargetDir::MoveToTargetDir(const InitArg& arg) : MoveToTargetBase(arg) {}

MoveToTargetDir::~MoveToTargetDir() = default;

bool MoveToTargetDir::init_(sead::Heap* heap) {
    return MoveToTargetBase::init_(heap);
}

void MoveToTargetDir::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveToTargetBase::enter_(params);

    if (auto* body = mActor->getMainBody())
        body->changeMotionType(ksys::phys::MotionType::Keyframed);

    mPrevTargetPos = *mDynTargetPos_d;
}

void MoveToTargetDir::leave_() {
    MoveToTargetBase::leave_();

    if (auto* body = mActor->getMainBody())
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
}

void MoveToTargetDir::loadParams_() {
    MoveToTargetBase::loadParams_();
    getDynamicParam(&mFrontDir_d, "FrontDir");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

// NON_MATCHING: pure codegen; only the stack slot allocation and instruction scheduling differ.
// All values, calls and branches are identical.
void MoveToTargetDir::calc_() {
    MoveToTargetBase::calc_();

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    sead::Matrix34f mtx;
    body->getTransform(&mtx);

    const sead::Vector3f forward = mtx.getBase(2);

    sead::Vector3f dir = mPrevTargetPos - *mDynTargetPos_d;
    dir.normalize();

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, forward, dir, sead::Vector3f::ey);
    body->setAngularVelocity(axis * angle * 30.0f);

    mPrevTargetPos = *mDynTargetPos_d;
}

bool MoveToTargetDir::advancePosTowardTarget(sead::Vector3f& pos, const sead::Vector3f& target) {
    MoveToTargetBase::advancePosTowardTarget(pos, target);
    return false;
}

f32 MoveToTargetDir::getMoveSpeed() {
    return *mRailMoveSpeed_m;
}

}  // namespace uking::action
