#include "Game/Actor/Action/actionArrowShootMove.h"

#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

// NON_MATCHING: the compiler schedules the zero-initialisation of the second accessor before the
// first acquire call and picks the opposite stack slots; the calls and values are identical.
bool isActorLinkValidArrowHitTarget(ksys::act::Actor*, ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess actor_accessor;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    actor_accessor.acquireActor(accessor);

    if (!uking::ai::linkHasAtkWithAttackInfoMaybe(actor_accessor))
        return false;

    if (uking::act::isTgtBodyGroupInactiveMaybe(actor_accessor, true))
        return false;

    return !uking::act::hasNoDamageReactionEffectForArrowMaybe(actor_accessor);
}

ArrowShootMove::ArrowShootMove(const InitArg& arg) : ksys::act::ai::Action(arg) {
    _14a = 0;
    _148 = 0;
    _144 = 0;
}

void ArrowShootMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ArrowShootMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void ArrowShootMove::loadParams_() {
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mFirstSpeed_d, "FirstSpeed");
    getDynamicParam(&mAccel_d, "Accel");
    getDynamicParam(&mAimSpeed_d, "AimSpeed");
    getDynamicParam(&mFallAccel_d, "FallAccel");
    getDynamicParam(&mFallAimSpeed_d, "FallAimSpeed");
    getDynamicParam(&mGravity_d, "Gravity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAtPoint_d, "AtPoint");
    getDynamicParam(&mAtRange_d, "AtRange");
    getDynamicParam(&mAtImpulse_d, "AtImpulse");
    getDynamicParam(&mAtImpact_d, "AtImpact");
    getDynamicParam(&mRelativeVel_d, "RelativeVel");
    getDynamicParam(&mAtAttr_d, "AtAttr");
    getStaticParam(&mFallSpeedRatioByRange_s, "FallSpeedRatioByRange");
    getDynamicParam(&mAtMinDamage_d, "AtMinDamage");
}

void ArrowShootMove::calc_() {
    ksys::act::ai::Action::calc_();
}

void ArrowShootMove::syncAttachedBodyToMainBody() {
    if (!mAttackRigidBody)
        return;
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    sead::Vector3f translation;
    body->getLinearVelocity(&translation);
    translation = translation * (1.0f / 30.0f);
    translation *= ksys::VFR::instance()->getDeltaFrame();

    sead::Vector3f axis;
    body->getAngularVelocity(&axis);
    axis = axis * (1.0f / 30.0f);
    axis *= ksys::VFR::instance()->getDeltaFrame();

    sead::Matrix34f transform;
    body->getTransform(&transform);
    const auto pos = transform.getTranslation() + translation;
    const sead::Matrix33f orientation(transform);
    const f32 angle = axis.normalize();
    sead::Quatf rotation;
    rotation.setAxisRadian(axis, angle);
    sead::Matrix33f delta;
    delta.fromQuat(rotation);
    sead::Matrix33f result;
    result.setMul(orientation, delta);
    const sead::Matrix34f target(result, pos);
    mAttackRigidBody->changePositionAndRotation(target);
}

inline void ArrowShootMove::updateSpeed() {
    mSpeedVFR += mAccel;
    if (mAccel < 0.0f)
        mSpeedVFR.setToMax(mAimSpeed);
    else if (mAccel > 0.0f)
        mSpeedVFR.setToMin(mAimSpeed);
    mSpeedVFR.updateStats();
}

void ArrowShootMove::updateFallVelocity() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    updateSpeed();
    sead::Vector3f velocity{mVelocity.x, mVelocity.y, mVelocity.z};
    if (isArrowRelativeVelocityEnabled()) {
        const auto relative = *mRelativeVel_d;
        velocity -= relative;
    }
    velocity.normalize();
    velocity = velocity * mSpeedVFR.value + mGravity;
    if (isArrowRelativeVelocityEnabled()) {
        const auto relative = *mRelativeVel_d;
        velocity += relative;
    }
    mVelocity = velocity;
    body->setLinearVelocity(velocity * 30.0f);
}

void ArrowShootMove::updateVelocity() {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    updateSpeed();
    sead::Vector3f dir;
    calcAimDir(&dir);
    auto velocity = mSpeedVFR.value * dir;
    if (isArrowRelativeVelocityEnabled()) {
        const auto relative = *mRelativeVel_d;
        velocity += relative;
    }
    if (mFlightState == FlightState::Launch) {
        velocity.normalize();
        velocity *= 0.01f;
    }
    mVelocity = velocity;
    body->setLinearVelocity(velocity * 30.0f);
}

f32 ArrowShootMove::getStickOffset() {
    return 0.5f;
}

bool ArrowShootMove::isSpecialHitActor(ksys::act::ActorLinkConstDataAccess*) {
    return false;
}

void ArrowShootMove::onHitSpecialActor(bool*, ksys::act::ActorLinkConstDataAccess*) {}

f32 ArrowShootMove::getRayCastExtraDist() {
    return 0.0f;
}

void ArrowShootMove::onStick() {}

}  // namespace uking::action
