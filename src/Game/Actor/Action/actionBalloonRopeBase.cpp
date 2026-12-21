#include "Game/Actor/Action/actionBalloonRopeBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Profiles/actRopeBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

BalloonRopeBase::BalloonRopeBase(const InitArg& arg) : BalloonBase(arg) {}

BalloonRopeBase::~BalloonRopeBase() {
    // Keep the derived vtable installed while the members are destroyed.
    asm volatile("" ::: "memory");
}

bool BalloonRopeBase::init_(sead::Heap* heap) {
    return BalloonBase::init_(heap);
}

void BalloonRopeBase::enter_(ksys::act::ai::InlineParamPack* params) {
    BalloonBase::enter_(params);

    auto* actor = mActor;
    setGravityFactor(0.1f);
    setBaseHeight(actor->getMtx().getTranslation().y);

    auto* hungActor = sead::DynamicCast<ksys::act::Actor>(actor->getConnectedCalcChild());
    ksys::phys::RigidBody* hungBody = nullptr;
    if (hungActor)
        hungBody = hungActor->findPhysicsBodyByName("Body", mConnectRigidName_d.cstr());

    if (auto* handle = *mRopeActorHandle_d) {
        if (auto* ropeActor = sead::DynamicCast<ksys::act::RopeBase>(handle->getProc())) {
            attachRope(hungActor, hungBody, mConnectRigidOffset_d, ropeActor);
            ropeActor->disableStretchCheck();
            handle->releaseAndWakeProc();
            mConnectReleaseTimer.reset(*mConnectReleaseTimer_s, -1.0f);
            return;
        }
    }

    mConnectReleaseTimer.reset(0.0f, 0.0f);
    actor->resetConnectedCalcChild(false);
}

void BalloonRopeBase::leave_() {
    BalloonBase::leave_();
    setGravityFactor(1.0f);

    auto* actor = mActor;
    if (actor->getConnectedCalcChild())
        actor->resetConnectedCalcChild(false);
}

void BalloonRopeBase::loadParams_() {
    BalloonBase::loadParams_();
    getStaticParam(&mConnectReleaseTimer_s, "ConnectReleaseTimer");
    getStaticParam(&mClampWindForceScale_s, "ClampWindForceScale");
    getStaticParam(&mReduceVel_s, "ReduceVel");
    getDynamicParam(&mConnectRigidName_d, "ConnectRigidName");
    getDynamicParam(&mConnectRigidOffset_d, "ConnectRigidOffset");
    getDynamicParam(&mRopeActorHandle_d, "RopeActorHandle");
}

f32 BalloonRopeBase::getWindSpeedY() {
    const f32 min_windSpeed = -*mClampWindForceScale_s;
    return sead::Mathf::clamp(BalloonBase::getWindSpeedY(), min_windSpeed, *mClampWindForceScale_s);
}

f32 BalloonRopeBase::chaseRiseSpeed(f32 current, f32 target, f32 rate) {
    if (current < target) {
        const f32 next = current + rate * 0.2f;
        if (target <= next || next < current)
            return target;
        return next;
    }

    if (current > target) {
        const f32 next = current - rate * 0.1f;
        if (target >= next || next > current)
            return target;
        return next;
    }

    return current;
}

void BalloonRopeBase::setupRopeContactLayers(ksys::phys::RigidBody* ropeBody,
                                             ksys::phys::RigidBody* hungBody,
                                             ksys::act::RopeBase* ropeActor) {
    if (!ropeActor)
        return;

    ropeActor->enableAllContactLayers();
    ropeActor->enableContactLayer(ksys::phys::ContactLayer::EntityRope);
    ropeActor->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    ropeActor->enableContactLayer(ksys::phys::ContactLayer::EntityGroundObject);
    ropeActor->enableContactLayer(ksys::phys::ContactLayer::EntityObject);
    ropeActor->enableContactLayer(ropeBody->getContactLayer());
    ropeActor->enableContactLayer(hungBody->getContactLayer());
}

// NON_MATCHING: codegen only. When the gravity vector is scaled, the compiler keeps the three
// components and the scale factor in different registers and schedules the factor load between
// the loads of the vector's components; the arithmetic and the values written are identical.
void BalloonRopeBase::calc_() {
    const sead::Vector3f windSpeed = BalloonBase::getWindSpeed();
    if (sead::Mathf::sqrt(windSpeed.x * windSpeed.x + windSpeed.z * windSpeed.z) < 1.0f) {
        auto* actor = mActor;
        sead::Vector3f gravity;
        uking::act::getActorGravity(&gravity, actor);
        gravity = gravity * (1.0f / 900.0f);
        uking::act::dampHorizontalLinearVelocity(actor, gravity, *mReduceVel_s);
    }

    // The rope is released once the connect release timer has run out.
    if (!(mConnectReleaseTimer.value <= sead::Mathf::epsilon())) {
        mConnectReleaseTimer.update();
        if (mConnectReleaseTimer.value <= sead::Mathf::epsilon()) {
            auto* actor = mActor;
            if (actor->getConnectedCalcChild())
                actor->resetConnectedCalcChild(false);
        }
    }

    BalloonBase::calc_();
}

}  // namespace uking::action
