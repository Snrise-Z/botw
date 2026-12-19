#include "Game/Actor/Action/actionRemainsWaterBulletAction.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/MathUtil.h"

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

// NON_MATCHING: the compiler hoists the load of the sign-animation flag above the comparison
// against the timer value and reads the timer value back through the action pointer instead of
// the timer's address; the comparisons, the calls and the values stored are otherwise identical.
void RemainsWaterBulletAction::updateLifeTimer() {
    if (*mEndTimer_s > 0.0f) {
        // The action fails once the timer has run out, unless the sign animation is still playing.
        if (mTimer.value <= sead::Mathf::epsilon()) {
            if (!mIsSignASStarted || isFinishedAS(0, 0))
                setFailed();
            return;
        }

        mTimer.update();

        // The timer may have run out while it was being ticked down.
        if (mTimer.value <= sead::Mathf::epsilon()) {
            if (!mIsSignASStarted || isFinishedAS(0, 0))
                setFailed();
            return;
        }

        // Once the time left has dropped to the frame count of the sign animation, play it and
        // stretch its playback rate so that it finishes together with the timer.
        if (!mIsSignASStarted && static_cast<f32>(*mSignASFrame_s) >= mTimer.value &&
            !mSignASName_s.isEmpty()) {
            mIsSignASStarted = true;
            playAS(mSignASName_s.cstr(), false, 0, 0, -1.0f);

            if (auto* as_list = mActor->getASList()) {
                const f32 start_frame =
                    as_list->getSequenceValue(0, 0, ksys::as::getSlotStartFrame, 0);
                const f32 end_frame = as_list->getSequenceValue(0, 0, ksys::as::getSlotEndFrame, 0);
                const f32 frame_num = start_frame - end_frame;
                if (frame_num > 0.0f) {
                    as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setRate,
                                                    frame_num / mTimer.value);
                }
            }
        }

        if (mTimer.value <= sead::Mathf::epsilon() && (!mIsSignASStarted || isFinishedAS(0, 0)))
            setFailed();
    }
}

// NON_MATCHING: the compiler reloads the actor pointer from the action instead of keeping it in
// a register, schedules the matrix products before the rotation speed and omits the register
// setup of the argument the matrix construction call never reads; the arithmetic, the
// comparisons and the calls are otherwise identical.
void RemainsWaterBulletAction::updateRotation() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    // When this is set, the actor faces away from the actor it is linked to.
    if (*mUseParentRevDirRot_s) {
        if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(mActor)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&bullet->mLinkedActorLink, &accessor)) {
                const sead::Matrix34f& linked_mtx = accessor.getActorMtx();
                const sead::Matrix34f& actor_mtx = mActor->getMtx();

                sead::Vector3f dir{actor_mtx(0, 3) - linked_mtx(0, 3), 0.0f,
                                   actor_mtx(2, 3) - linked_mtx(2, 3)};
                if (dir.length() > 0.0f) {
                    dir.normalize();

                    sead::Matrix34f mtx;
                    ksys::util::makeMtxFromForwardAndUp(&mtx, dir, sead::Vector3f::ey,
                                                        sead::Vector3f::zero);
                    body->changeRotation(mtx, sead::Mathf::epsilon());
                    return;
                }
            }
        }
    }

    // Spin the body around the diagonal of its own frame; the spin speed grows from the minimum
    // to the maximum rotation speed as the life timer runs out.
    f32 ratio = 1.0f;
    if (*mEndTimer_s > 0.0f && mTimer.value > sead::Mathf::epsilon())
        ratio = sead::Mathf::clamp(1.0f - mTimer.value / *mEndTimer_s, 0.0f, 1.0f);

    const f32 rot_spd = sead::Mathf::clampMin(ratio * *mMaxRotSpd_s, *mMinRotSpd_s);

    sead::Vector3f angular_velocity(1.0f, 1.0f, 1.0f);
    angular_velocity.normalize();
    angular_velocity.rotate(mActor->getMtx());
    angular_velocity *= rot_spd;
    body->setAngularVelocity(angular_velocity, sead::Mathf::epsilon());
}

}  // namespace uking::action
