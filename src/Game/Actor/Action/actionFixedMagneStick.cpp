#include "Game/Actor/Action/actionFixedMagneStick.h"

#include "Game/MagneMgr.h"
#include "KingSystem/ActorSystem/Reaction/actContactReactionUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/Constraint/physFixedCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

FixedMagneStick::FixedMagneStick(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FixedMagneStick::~FixedMagneStick() {
    if (mConstraint) {
        ksys::phys::Constraint::destroy(mConstraint);
        mConstraint = nullptr;
    }
}

bool FixedMagneStick::init_(sead::Heap* heap) {
    createConstraint(heap);
    return true;
}

void FixedMagneStick::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.reset(Flag::Changeable);
    mIsReleased = false;
    mIsAttached = false;
}

void FixedMagneStick::leave_() {
    mActor->emitBasicSigOff();

    if (mConstraint)
        mConstraint->disable();

    if (auto* body = mActor ? mActor->getMainBody() : nullptr)
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
}

// NON_MATCHING: the float max is lowered to the NaN-propagating variant instead of the plain
// maximum, and the release time store is scheduled before the timer reset instead of after it.
// The logic is identical.
void FixedMagneStick::calc_() {
    auto* actor = mActor;
    if (!actor)
        return;

    auto* body = actor->getMainBody();
    if (!body)
        return;

    if (!mIsAttached) {
        mIsAttached = tryAttachToNearestActor();
        if (mIsAttached) {
            const f32 release_time = sead::Mathf::max(*mGrabbedMagneReleaseTime_m, 1.0f);
            mTimer.reset(release_time);
            mReleaseTime = release_time;
            actor->emitBasicSigOn();
        }
    }

    if (mIsAttached) {
        if (mTimer.value > sead::Mathf::epsilon()) {
            mTimer.update();
        } else if (!mIsReleased) {
            if (auto* magne_mgr = MagneMgr::instance()) {
                magne_mgr->requestCancelMagneGrab();
                body->setMagneMassScalingTarget(true);
                body->setMagneMassScalingFactor(30.0f);
            }
            body->changeMotionType(ksys::phys::MotionType::Dynamic);
            body->setLinearDamping(mLinearDamping);
            body->setAngularDamping(mAngularDamping);
            mFlags.set(Flag::Changeable);
            mIsReleased = true;
        }
    }

    if (auto* unit = actor->getContactReactionUnit())
        unit->mDamageReactionTimer = 2;
}

void FixedMagneStick::loadParams_() {
    getMapUnitParam(&mGrabbedMagneReleaseTime_m, "GrabbedMagneReleaseTime");
    getAITreeVariable(&mMagneStickLength_a, "MagneStickLength");
    getAITreeVariable(&mIsTargetFixedAcceptor_a, "IsTargetFixedAcceptor");
}

}  // namespace uking::action
