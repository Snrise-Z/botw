#include "Game/Actor/Action/actionRotate.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

Rotate::Rotate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

Rotate::~Rotate() = default;

bool Rotate::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void Rotate::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    switch (*mRotAxis_m) {
    case 0:
        mRotateAxis.set(sead::Vector3f::ex);
        break;
    case 1:
        mRotateAxis.set(sead::Vector3f::ey);
        break;
    case 2:
        mRotateAxis.set(sead::Vector3f::ez);
        break;
    }

    const f32 angle = sead::Mathf::deg2rad(*mTiltAngle_m);
    if (*mIsReturn_s) {
        mTargetRotation.set(sead::Vector3f::zero);
        mCurRotation = mRotateAxis * angle + mTargetRotation;
        return;
    }

    mCurRotation.set(sead::Vector3f::zero);
    mTargetRotation = mRotateAxis * angle + mCurRotation;
    actor->emitBasicSigOn();
    actor->setRevivalFlagForUsed(true);
}

void Rotate::leave_() {
    ksys::act::ai::Action::leave_();
}

void Rotate::loadParams_() {
    getStaticParam(&mIsReturn_s, "IsReturn");
    getMapUnitParam(&mRotAxis_m, "RotAxis");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
    getMapUnitParam(&mTiltAngularSpeed_m, "TiltAngularSpeed");
}

void Rotate::calc_() {
    auto* actor = mActor;
    const f32 speed = sead::Mathf::deg2rad(*mTiltAngularSpeed_m);
    if (ksys::VFR::chaseVec(&mCurRotation, mTargetRotation, speed))
        setFinished();

    auto* body = actor->getMainBody();
    if (!body)
        return;

    sead::Matrix34f mtx;
    actor->getHomeMtx(&mtx);
    sead::Matrix34f rot_mtx;
    rot_mtx.makeR(mCurRotation);
    mtx.setMul(mtx, rot_mtx);
    body->changePositionAndRotation(mtx, sead::Mathf::epsilon());
}

}  // namespace uking::action
