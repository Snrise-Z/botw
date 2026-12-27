#include "Game/Actor/Action/actionSwitchStepSliderConstraint.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndEnvSoundChannel.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

SwitchStepSliderConstraint::SwitchStepSliderConstraint(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SwitchStepSliderConstraint::~SwitchStepSliderConstraint() = default;

bool SwitchStepSliderConstraint::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SwitchStepSliderConstraint::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void SwitchStepSliderConstraint::leave_() {
    ksys::act::ai::Action::leave_();
}

void SwitchStepSliderConstraint::applyParams() {
    mFieldBodyGroup = mActor->getFieldBodyGroup();
}

void SwitchStepSliderConstraint::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mImpulse_s, "Impulse");
    getStaticParam(&mMinLimit_s, "MinLimit");
    getStaticParam(&mMaxLimit_s, "MaxLimit");
    getStaticParam(&mSwTh_s, "SwTh");
    getStaticParam(&mFriction_s, "Friction");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mOnASName_s, "OnASName");
    getStaticParam(&mOffASName_s, "OffASName");
}

void SwitchStepSliderConstraint::calc_() {
    ksys::act::ai::Action::calc_();
}

void SwitchStepSliderConstraint::applyButtonMotion(ksys::phys::RigidBody* body,
                                                   const sead::Vector3f& impulse,
                                                   const sead::Vector3f&) {
    body->applyLinearImpulse(body->getTimeFactor() * impulse);
}

void SwitchStepSliderConstraint::updateMovingSound(f32 pos) {
    auto* actor = mActor;
    if (!actor)
        return;

    const f32 range = (mMaxLimitPos - mMinLimitPos).length();
    f32 speed = sead::Mathf::abs(pos - mPrevPos);
    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (delta > 0.0f)
        speed /= delta;
    mPrevPos = pos;

    if (auto* effects = actor->getXLink()) {
        if (auto* user = effects->mSLinkUserInstance)
            user->setPropertyValue(3, speed * 1000.0f);
    }

    if (pos >= 0.001f && pos <= range - 0.001f && speed > 0.0001f) {
        if (!ksys::snd::env::getChannelEvent(mMovingSound))
            mMovingSound = ksys::snd::searchAndEmitSLink(actor, "moving", false);
    } else {
        ksys::snd::env::fadeChannel(mMovingSound);
    }
}

}  // namespace uking::action
