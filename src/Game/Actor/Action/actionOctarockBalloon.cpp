#include "Game/Actor/Action/actionOctarockBalloon.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"

namespace uking::action {

OctarockBalloon::OctarockBalloon(const InitArg& arg)
    : BalloonRopeBase(arg), mSignTimer(mActor, 0.0f, 0.0f) {}

// NON_MATCHING: the compiler drops the store of the derived vtable pointer because the base
// destructor immediately overwrites it with its own vtable pointer. No other codegen difference.
OctarockBalloon::~OctarockBalloon() {}

bool OctarockBalloon::init_(sead::Heap* heap) {
    return BalloonRopeBase::init_(heap);
}

// NON_MATCHING: the two stores that reset the sign timer value are emitted in a different order.
void OctarockBalloon::enter_(ksys::act::ai::InlineParamPack* params) {
    swapMainBody();
    BalloonRopeBase::enter_(params);

    mState = State::None;

    if (auto* body = sead::DynamicCast<ksys::phys::SphereRigidBody>(getActor()->getMainBody())) {
        mRadius = body->getRadius();
        mTranslate.set(body->getTranslate());

        const f32 scale = *mTargetScale_s;

        if (auto* chemical = sead::DynamicCast<ksys::phys::SphereRigidBody>(
                ksys::act::getChemicalBody(getActor()))) {
            chemical->setTranslate(
                sead::Vector3f(mTranslate.x * scale, mTranslate.y * scale, mTranslate.z * scale));
            chemical->setRadius(mRadius * scale);
            chemical->resetInertiaAndCenterOfMass();
        }

        if (auto* body_set = getActor()->getRigidBodyByName(ksys::act::getStr_Tgt().cstr())) {
            auto& bodies = body_set->getRigidBodies();
            if (bodies.size() >= 1) {
                if (auto* tgt_body = sead::DynamicCast<ksys::phys::SphereRigidBody>(bodies[0])) {
                    tgt_body->setTranslate(sead::Vector3f(
                        mTranslate.x * scale, mTranslate.y * scale, mTranslate.z * scale));
                    tgt_body->setRadius(mRadius * scale);
                    tgt_body->resetInertiaAndCenterOfMass();
                }
            }
        }
    } else {
        mRadius = -1.0f;
        mTranslate.set(0.0f, 0.0f, 0.0f);
    }

    if (!mStartASName_s.isEmpty()) {
        mState = State::Start;
        playAS(mStartASName_s.cstr(), false, 0, 0, -1.0f);
    } else {
        mState = State::Float;
    }

    mSignTimer.reset(sead::Mathf::max(*mStartSignTimer_s, 0.0f));
}

void OctarockBalloon::leave_() {
    BalloonRopeBase::leave_();
}

void OctarockBalloon::loadParams_() {
    BalloonRopeBase::loadParams_();
    getStaticParam(&mTargetScale_s, "TargetScale");
    getStaticParam(&mStartSignTimer_s, "StartSignTimer");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mSignASName_s, "SignASName");
}

void OctarockBalloon::swapMainBody() {
    auto* actor = getActor();

    auto* swap_body =
        actor->findPhysicsBodyByName(ksys::act::getStr_EntitySensor().cstr(), "SwapBody");
    auto* main_body = actor->getMainBody();
    if (!main_body || !swap_body || main_body == swap_body)
        return;

    swap_body->setTransform(main_body->getTransform(), ksys::phys::PropagateToLinkedMotions{true});
    swap_body->setAngularVelocity(main_body->getAngularVelocity(), sead::Mathf::epsilon());
    swap_body->setLinearVelocity(main_body->getLinearVelocity(), sead::Mathf::epsilon());
    swap_body->addToWorld();

    if (auto* body_set = actor->getRigidBodyByName(ksys::act::getStr_Tgt().cstr())) {
        auto& bodies = body_set->getRigidBodies();
        if (bodies.size() >= 1) {
            if (auto* body = bodies[0]) {
                body->setLinkedRigidBody(nullptr);
                body->setTransform(main_body->getTransform(),
                                   ksys::phys::PropagateToLinkedMotions{true});
                body->setLinkedRigidBody(swap_body);
            }
        }
    }

    if (auto* chemical_body = ksys::act::getChemicalBody(actor)) {
        chemical_body->setLinkedRigidBody(nullptr);
        chemical_body->setTransform(main_body->getTransform(),
                                    ksys::phys::PropagateToLinkedMotions{true});
        chemical_body->setLinkedRigidBody(swap_body);
    }

    actor->setMainBody(swap_body);
    main_body->removeFromWorld();
}

// NON_MATCHING: the actor's AS list is loaded before the result of the sphere-body cast is tested
// (instruction scheduling); the control flow and the logic are identical.
void OctarockBalloon::calc_() {
    BalloonRopeBase::calc_();

    if (mSignTimer.getValue() > sead::Mathf::epsilon())
        mSignTimer.update();

    if (mState == State::Start) {
        if (auto* body =
                sead::DynamicCast<ksys::phys::SphereRigidBody>(getActor()->getMainBody())) {
            auto* as = getActor()->getASList();
            if (as && *mTargetScale_s > 0.0f) {
                f32 scale = *mTargetScale_s;
                if (!isFinishedAS(0, 0)) {
                    const f32 frame_rate =
                        as->getSequenceValue(0, 0, ksys::as::getSlotFrameRate, 0);
                    const f32 frame = as->getSequenceValue(0, 0, ksys::as::getSlotFrame, 0);
                    const f32 ratio = sead::Mathf::clamp(frame_rate / frame, 0.0f, 1.0f);
                    scale = ratio * (*mTargetScale_s - 1.0f) + 1.0f;
                }

                body->setTranslate(sead::Vector3f(mTranslate.x * scale, mTranslate.y * scale,
                                                  mTranslate.z * scale));
                body->setRadius(mRadius * scale);
                body->resetInertiaAndCenterOfMass();
            }
        }

        if (isFinishedAS(0, 0))
            mState = State::Float;
    }

    if (mState != State::Float)
        return;

    if (*mStartSignTimer_s > 0.0f && mSignTimer.getValue() <= sead::Mathf::epsilon() &&
        !mSignASName_s.isEmpty()) {
        playAS(mSignASName_s.cstr(), false, 0, 0, -1.0f);
        mState = State::Sign;
    }
}

// NON_MATCHING: the actor position is loaded after the height limit pointer is selected
// (instruction scheduling); the logic is identical.
bool OctarockBalloon::shouldBreak() {
    if (BalloonBase::isAboveBreakHeightMaybe()) {
        if (mState != State::Start)
            return true;

        const float* limit = mUsesRemainsHeightLimit ? mRemainsHeightLimit_s : mHeightLimit_s;
        if (getActor()->getMtx().getTranslation().y > *limit + 10.0f)
            return true;
    }

    if (*mStartSignTimer_s > 0.0f && !mSignASName_s.isEmpty()) {
        if (auto* life = getActor()->getLife()) {
            if (*life < 1)
                return true;
        }

        if (mState == State::Sign)
            return isFinishedAS(0, 0);

        return false;
    }

    return BalloonBase::shouldBreak();
}

}  // namespace uking::action
