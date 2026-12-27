#include "Game/Actor/Action/actionIgnitedThrown.h"

#include <math/seadMathCalcCommon.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Util.h>
#include "KingSystem/ActorSystem/Reaction/actContactReactionUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

IgnitedThrown::IgnitedThrown(const InitArg& arg) : ksys::act::ai::Action(arg) {}

IgnitedThrown::~IgnitedThrown() = default;

bool IgnitedThrown::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void IgnitedThrown::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void IgnitedThrown::leave_() {
    ksys::act::ai::Action::leave_();
}

void IgnitedThrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mDamageScale_s, "DamageScale");
    getStaticParam(&mFinishWaterDepth_s, "FinishWaterDepth");
    getStaticParam(&mIsScaling_s, "IsScaling");
    getStaticParam(&mIsFinishedByOneHit_s, "IsFinishedByOneHit");
    getStaticParam(&mIsFadeIn_s, "IsFadeIn");
    getStaticParam(&mIsAbleGuard_s, "IsAbleGuard");
    getStaticParam(&mIsForceOnly_s, "IsForceOnly");
    getStaticParam(&mAS_s, "AS");
}

void IgnitedThrown::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: The original compares signs represented as +1.0f and -1.0f. Clang compares the
// ordered nonnegative tests directly and merges the two paths to the contact state check.
void IgnitedThrown::updateThrownEffectOnVelocityChange() {
    if (!mUseThrownSound)
        return;

    auto* actor = mActor;
    auto* effects = actor->getXLink();
    if (!effects || !effects->mSLinkUserInstance)
        return;

    const auto reversed = [](f32 velocity, f32 previous) {
        return (velocity >= 0.0f) != (previous >= 0.0f) &&
               sead::Mathf::abs(velocity - previous) >= 0.2f;
    };
    const auto& velocity = actor->getVelocity();
    const bool changed = reversed(velocity.x, mPreviousVelocity.x) ||
                         reversed(velocity.y, mPreviousVelocity.y) ||
                         reversed(velocity.z, mPreviousVelocity.z);
    if (!changed || mFirstSoundUpdate)
        effects->mSLinkUserInstance->setPropertyValue(3, velocity.y);

    const auto* reaction = mActor->getContactReactionUnit();
    if (reaction && reaction->mFieldReactionState > 0) {
        auto* event = mThrownSound.getEvent();
        if (event && event->getCreateId() == u32(mThrownSound.getCreateId())) {
            auto* user = event->getUserInstance();
            user->checkAndErrorCallInCalc(
                "HandleSLink::fade(%s)",
                xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
            user->printLogFadeOrKill(mThrownSound.getEvent(), "HandleSLink::fade(%s)",
                                     xlink2::solveOffset<char>(
                                         mThrownSound.getEvent()->getAssetCallTable()->keyNamePos));
            mThrownSound.getEvent()->fade(-1);
        }
        mRestartThrownSound = true;
    } else {
        if (mRestartThrownSound || mFirstSoundUpdate) {
            auto handle = ksys::snd::searchAndEmitSLink(mActor, "Thrown", false);
            mThrownSound.setCreateId(handle.getCreateId());
            mThrownSound.setResource(handle.getResource());
        }
        mRestartThrownSound = false;
    }

    mPreviousVelocity = actor->getVelocity();
    mFirstSoundUpdate = false;
}

}  // namespace uking::action
