#include "Game/Actor/Action/actionGolemThrowPartsBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

GolemThrowPartsBase::GolemThrowPartsBase(const InitArg& arg) : ActionWithAS(arg) {}

GolemThrowPartsBase::~GolemThrowPartsBase() = default;

bool GolemThrowPartsBase::init_(sead::Heap* heap) {
    return ActionWithAS::init_(heap);
}

void GolemThrowPartsBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionWithAS::enter_(params);
}

void GolemThrowPartsBase::leave_() {
    ActionWithAS::leave_();
}

void GolemThrowPartsBase::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mTgtBodyName_s, "TgtBodyName");
    getStaticParam(&mChmObjectName_s, "ChmObjectName");
    ai::loadPartsParamsByIndex(&mPartParams[0], this, 0);
    ai::loadPartsParamsByIndex(&mPartParams[1], this, 1);
    mPartReleased[0] = false;
    mPartReleased[1] = false;
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

void GolemThrowPartsBase::calc_() {
    ActionWithAS::calc_();
}

// NON_MATCHING: the compiler branches on each null pointer instead of combining the three
// output checks. All four pointers must be valid before any transforms or velocities are read.
void GolemThrowPartsBase::calcPartLaunchVelocityAndMtx(sead::Vector3f* velocity,
                                                       sead::Vector3f* ang_vel,
                                                       sead::Matrix34f* mtx,
                                                       ksys::phys::RigidBody* rb) {
    if (!velocity || !ang_vel || !mtx || !rb)
        return;

    rb->getTransform(mtx);
    *ang_vel = rb->getAngularVelocity() * (1.0f / 30.0f);
    *velocity = rb->getLinearVelocity() * (1.0f / 30.0f);
}

}  // namespace uking::action
