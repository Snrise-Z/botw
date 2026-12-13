#include "Game/Actor/AI/behaviorGuardFrontBarrier.h"

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

GuardFrontBarrier::GuardFrontBarrier(const InitArg& arg) : GuardFrontBarrierBase(arg) {}

GuardFrontBarrier::~GuardFrontBarrier() {
    // Explicitly destroy the string member; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mTgtName.~SafeStringBase();
}

bool GuardFrontBarrier::init_(sead::Heap* heap) {
    return GuardFrontBarrierBase::init_(heap);
}

void GuardFrontBarrier::enter() {
    GuardFrontBarrierBase::enter();

    sead::Matrix34f mtx;
    calcBarrierMtx(&mtx);

    mEffect.setMtxELink(mtx);

    ksys::phys::RigidBody* body =
        mActor->findPhysicsBodyByName(ksys::act::getStr_Tgt().cstr(), mTgtName.cstr());
    if (body != nullptr) {
        if (body->isAddedToWorld())
            body->changePositionAndRotation(mtx);
        else
            body->setTransform(mtx);
    }
}

void GuardFrontBarrier::calc() {
    GuardFrontBarrierBase::calc();

    sead::Matrix34f mtx;
    calcBarrierMtx(&mtx);

    mEffect.setMtxELink(mtx);

    ksys::phys::RigidBody* body =
        mActor->findPhysicsBodyByName(ksys::act::getStr_Tgt().cstr(), mTgtName.cstr());
    if (body != nullptr) {
        if (body->isAddedToWorld())
            body->changePositionAndRotation(mtx);
        else
            body->setTransform(mtx);
    }
}

void GuardFrontBarrier::leave() {
    GuardFrontBarrierBase::leave();

    ksys::phys::RigidBody* body =
        mActor->findPhysicsBodyByName(ksys::act::getStr_Tgt().cstr(), mTgtName.cstr());
    if (body != nullptr && body->isAddedToWorld()) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }
}

void GuardFrontBarrier::loadParams() {
    GuardFrontBarrierBase::loadParams();
    getString(&mTgtName, "TgtName");
}

void GuardFrontBarrier::calcBarrierMtx(sead::Matrix34f* mtx) {
    *mtx = mActor->getMtx();
}

}  // namespace uking::behavior
