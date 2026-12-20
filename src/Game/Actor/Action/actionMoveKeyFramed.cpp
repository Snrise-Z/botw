#include "Game/Actor/Action/actionMoveKeyFramed.h"

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

MoveKeyFramed::MoveKeyFramed(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveKeyFramed::~MoveKeyFramed() = default;

bool MoveKeyFramed::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MoveKeyFramed::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* body = mActor->getMainBody();
    if (!body) {
        setFailed();
    } else if (body->getMotionType() != ksys::phys::MotionType::Keyframed) {
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
    }
    mFlags.set(Flag::Changeable);
}

void MoveKeyFramed::leave_() {
    ksys::act::ai::Action::leave_();
}

void MoveKeyFramed::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAxisY_d, "AxisY");
    getDynamicParam(&mAxisZ_d, "AxisZ");
}

// NON_MATCHING: pure codegen; the identity matrix is built by copying a constant out of memory
// instead of with immediate stores, and the two axes are loaded before they are normalised. The
// basis matrix and all stored values are identical.
void MoveKeyFramed::calc_() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    sead::Vector3f axisY = *mAxisY_d;
    sead::Vector3f axisZ = *mAxisZ_d;
    axisY.normalize();
    axisZ.normalize();
    const sead::Vector3f axisX = axisY.cross(axisZ);

    sead::Matrix34f mtx;
    mtx.makeIdentity();
    mtx.setBase(0, axisX);
    mtx.setBase(1, axisY);
    mtx.setBase(2, axisZ);
    mtx.setTranslation(*mTargetPos_d);

    body->changePositionAndRotation(mtx);
}

}  // namespace uking::action
