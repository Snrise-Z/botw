#include "Game/Actor/Action/actionSweepCollision.h"

#include "Game/Actor/Area/actSweepCollision.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyFromShape.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

SweepCollision::SweepCollision(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SweepCollision::~SweepCollision() = default;

bool SweepCollision::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SweepCollision::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = sead::DynamicCast<uking::act::SweepCollision>(getActor());
    if (!actor)
        return;

    auto* body = actor->mRigidBody;
    if (!body)
        return;

    body->setContactLayer(ksys::phys::ContactLayer::EntityNoHit);

    if (sead::IsDerivedFrom<ksys::phys::RigidBodyFromShape>(body))
        static_cast<ksys::phys::CapsuleRigidBody*>(body)->setRadius(0.1f);
}

void SweepCollision::leave_() {
    ksys::act::ai::Action::leave_();
}

void SweepCollision::loadParams_() {}

void SweepCollision::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
