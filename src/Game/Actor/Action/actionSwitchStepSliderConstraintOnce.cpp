#include "Game/Actor/Action/actionSwitchStepSliderConstraintOnce.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndSound.h"

namespace uking::action {

SwitchStepSliderConstraintOnce::SwitchStepSliderConstraintOnce(const InitArg& arg)
    : SwitchStepSliderConstraint(arg) {
    mIsLinkedBasicSig = false;
}

bool SwitchStepSliderConstraintOnce::init_(sead::Heap* heap) {
    return SwitchStepSliderConstraint::init_(heap);
}

void SwitchStepSliderConstraintOnce::enter_(ksys::act::ai::InlineParamPack* params) {
    SwitchStepSliderConstraint::enter_(params);

    mIsLinkedBasicSig = mActor->checkLinkBasicSig();
}

void SwitchStepSliderConstraintOnce::leave_() {
    SwitchStepSliderConstraint::leave_();
}

void SwitchStepSliderConstraintOnce::loadParams_() {
    SwitchStepSliderConstraint::loadParams_();
}

void SwitchStepSliderConstraintOnce::calc_() {
    mIsLinkedBasicSig = mActor->checkLinkBasicSig();

    SwitchStepSliderConstraint::calc_();
}

void SwitchStepSliderConstraintOnce::applyButtonMotion(ksys::phys::RigidBody* body,
                                                       const sead::Vector3f& impulse,
                                                       const sead::Vector3f& pos) {
    if (mIsLinkedBasicSig) {
        body->changePosition(pos, ksys::phys::KeepAngularVelocity{true});
        return;
    }

    body->applyLinearImpulse(impulse);
}

void SwitchStepSliderConstraintOnce::updateSwitchState(f32 dist) {
    // The switch only reacts once the slider has reached the threshold.
    if (dist <= 0.001f && !mIsOn && !mIsLinkedBasicSig) {
        auto* actor = mActor;
        actor->emitBasicSigOn();
        mIsOn = true;
        ksys::snd::searchAndEmitSLink(actor, "on", false);
        playASFromFirstParam();
    }
}

void SwitchStepSliderConstraintOnce::playInitialAS() {
    if (mActor->checkLinkBasicSig())
        playASFromFirstParam();
    else
        playASFromSecondParam();
}

}  // namespace uking::action
