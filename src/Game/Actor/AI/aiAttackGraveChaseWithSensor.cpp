#include "Game/Actor/AI/aiAttackGraveChaseWithSensor.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::ai {

AttackGraveChaseWithSensor::AttackGraveChaseWithSensor(const InitArg& arg)
    : AttackGraveChase(arg) {}

AttackGraveChaseWithSensor::~AttackGraveChaseWithSensor() {
    // Explicitly destroy the members so the destructor stays non-trivial and the compiler emits
    // the vtable pointer store, like the original; both member destructors are empty.
    mRigidBodyGroupName_s.~SafeStringBase();
    mRigidBodyName_s.~SafeStringBase();
}

bool AttackGraveChaseWithSensor::init_(sead::Heap* heap) {
    if (!AttackGraveChase::init_(heap))
        return false;

    return getActor()->findPhysicsBodyByName(mRigidBodyGroupName_s.cstr(),
                                             mRigidBodyName_s.cstr()) != nullptr;
}

void AttackGraveChaseWithSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    AttackGraveChase::enter_(params);

    auto* body =
        getActor()->findPhysicsBodyByName(mRigidBodyGroupName_s.cstr(), mRigidBodyName_s.cstr());
    if (!body) {
        setFailed();
        return;
    }

    if (!body->isAddedToWorld())
        body->addToWorld();
}

void AttackGraveChaseWithSensor::calc_() {
    AttackGraveChase::calc_();

    auto* body =
        getActor()->findPhysicsBodyByName(mRigidBodyGroupName_s.cstr(), mRigidBodyName_s.cstr());
    if (!body) {
        setFailed();
        return;
    }

    auto* contact_info = body->getContactPointInfo();
    if (!contact_info) {
        setFailed();
        return;
    }

    if (contact_info->begin() != contact_info->end())
        setFinished();
}

void AttackGraveChaseWithSensor::leave_() {
    AttackGraveChase::leave_();
}

void AttackGraveChaseWithSensor::loadParams_() {
    AttackGraveChase::loadParams_();
    getStaticParam(&mRigidBodyGroupName_s, "RigidBodyGroupName");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

}  // namespace uking::ai
