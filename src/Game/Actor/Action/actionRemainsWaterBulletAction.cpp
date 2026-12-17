#include "Game/Actor/Action/actionRemainsWaterBulletAction.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

RemainsWaterBulletAction::RemainsWaterBulletAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RemainsWaterBulletAction::~RemainsWaterBulletAction() = default;

bool RemainsWaterBulletAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the zero constant of the timer reset is kept in a different register, which makes
// the compiler also save that register; the resulting code is otherwise identical.
void RemainsWaterBulletAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.reset(Flag::Changeable);

    mTimer.reset(sead::Mathf::max(*mEndTimer_s, 0.0f));
    mIsSignASStarted = false;

    auto* body = mActor->getMainBody();
    if (!body)
        return;

    mPrevIgnroeWater = body->hasFlag(ksys::phys::RigidBody::Flag::IgnoreWater);
    body->setIgnoreWater(*mIgnroeWater_s);
    mGravityFactor = body->getGravityFactor();
    body->setGravityFactor(*mIgnoreGravity_s ? 0.0f : 1.0f);
}

void RemainsWaterBulletAction::leave_() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    body->setIgnoreWater(mPrevIgnroeWater);
    body->setGravityFactor(mGravityFactor);
}

void RemainsWaterBulletAction::loadParams_() {
    getStaticParam(&mSignASFrame_s, "SignASFrame");
    getStaticParam(&mMaxRotSpd_s, "MaxRotSpd");
    getStaticParam(&mMinRotSpd_s, "MinRotSpd");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIgnroeWater_s, "IgnroeWater");
    getStaticParam(&mIgnoreGravity_s, "IgnoreGravity");
    getStaticParam(&mUseParentRevDirRot_s, "UseParentRevDirRot");
    getStaticParam(&mSignASName_s, "SignASName");
}

void RemainsWaterBulletAction::calc_() {
    updateChaseVelocity();
    updateLifeTimer();
    updateRotation();
}

f32 RemainsWaterBulletAction::calcRemainingASRate() {
    if (mSignASName_s.isEmpty())
        return 0.0f;

    if (mIsSignASStarted) {
        auto* as_list = mActor->getASList();
        if (as_list) {
            const f32 frame = as_list->getSequenceValue(0, 0, ksys::as::getSlotFrame, 0);
            const f32 frame_rate = as_list->getSequenceValue(0, 0, ksys::as::getSlotFrameRate, 0);
            if (frame > 0.0f) {
                const f32 ratio = sead::Mathf::clamp(frame_rate / frame, 0.0f, 1.0f);
                return 1.0f - ratio;
            }
        }
    }

    return 1.0f;
}

}  // namespace uking::action
