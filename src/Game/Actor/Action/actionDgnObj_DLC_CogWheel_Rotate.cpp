#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_Rotate.h"

#include <math/seadMathCalcCommon.h>

#include "Game/GearMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

// NON_MATCHING: codegen only; the member initialiser stores are scheduled and paired up
// differently (the compiler combines the initialisers of neighbouring members into different
// store pairs than the original did, e.g. the constant 1.0f of a quaternion is paired with the
// next member instead of the constant 0.0f component before it). Every member is written with the
// same value as in the original.
DgnObj_DLC_CogWheel_Rotate::DgnObj_DLC_CogWheel_Rotate(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DgnObj_DLC_CogWheel_Rotate::~DgnObj_DLC_CogWheel_Rotate() = default;

bool DgnObj_DLC_CogWheel_Rotate::init_(sead::Heap* heap) {
    if (auto* actor = getActor()) {
        if (auto* body = actor->getMainBody())
            mMotionType = body->getMotionType();
    }

    if (auto* mgr = GearMgr::instance())
        mgr->setRotationSpeed(sead::Mathf::deg2rad(*mTargetAngularDisplPerSec_s));

    return true;
}

void DgnObj_DLC_CogWheel_Rotate::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void DgnObj_DLC_CogWheel_Rotate::leave_() {
    auto* actor = getActor();
    if (!actor)
        return;

    auto* body = actor->getMainBody();
    if (!body)
        return;

    body->clearDeactivationDisabled(mShouldClearDeactivationDisabled);
}

void DgnObj_DLC_CogWheel_Rotate::playRotateAS() {
    auto* mgr = GearMgr::instance();
    if (!mgr)
        return;

    if ((mgr->getGlobalFlags() & 1) == 0 && mCalcCount != 0)
        return;

    if (mgr->getRequestFlags(mgr->getRequestedDirection() ^ 1) & 1)
        playAS("Left", false, 0, 0, -1.0f);
    else
        playAS("Right", false, 0, 0, -1.0f);
}

void DgnObj_DLC_CogWheel_Rotate::calc_() {
    ksys::act::ai::Action::calc_();
}

void DgnObj_DLC_CogWheel_Rotate::loadParams_() {
    getStaticParam(&mTargetAngularDisplPerSec_s, "TargetAngularDisplPerSec");
    getDynamicParam(&mIsRegisteredFrame_d, "IsRegisteredFrame");
    getMapUnitParam(&mGearRatio_m, "GearRatio");
    getMapUnitParam(&mIsClockWiseRotation_m, "IsClockWiseRotation");
    getAITreeVariable(&mRotationOffset_a, "RotationOffset");
}

}  // namespace uking::action
