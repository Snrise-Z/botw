#include "Game/Actor/Action/actionRotatedWait.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

RotatedWait::RotatedWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RotatedWait::~RotatedWait() = default;

bool RotatedWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: codegen only; the compiler copies the selected axis vector with a different pair
// of load/store widths (three four-byte accesses instead of one eight-byte and one four-byte
// access). The axis that is stored is identical.
void RotatedWait::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (*mRotAxis_m) {
    case 0:
        mRotateAxis = sead::Vector3f::ex;
        break;
    case 1:
        mRotateAxis = sead::Vector3f::ey;
        break;
    case 2:
        mRotateAxis = sead::Vector3f::ez;
        break;
    }

    mFlags.set(Flag::Changeable);
    setFinished();
}

void RotatedWait::leave_() {
    ksys::act::ai::Action::leave_();
}

void RotatedWait::loadParams_() {
    getMapUnitParam(&mRotAxis_m, "RotAxis");
    getMapUnitParam(&mTiltAngle_m, "TiltAngle");
}

void RotatedWait::calc_() {
    auto* rigid_body = mActor->getMainBody();
    if (!rigid_body)
        return;

    sead::Matrix34f mtx;
    mActor->getHomeMtx(&mtx);

    sead::Vector3f rot = mRotateAxis * sead::Mathf::deg2rad(*mTiltAngle_m);
    sead::Matrix34f rot_mtx;
    rot_mtx.makeR(rot);
    mtx.setMul(mtx, rot_mtx);

    rigid_body->changePositionAndRotation(mtx, sead::Mathf::epsilon());
}

}  // namespace uking::action
