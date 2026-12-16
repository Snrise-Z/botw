#include "Game/Actor/Action/actionExplodeReserved.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySetParam.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physParamSet.h"
#include "KingSystem/Resource/Actor/resResourcePhysics.h"

namespace uking::action {

ExplodeReserved::ExplodeReserved(const InitArg& arg) : StopASPlay(arg) {}

ExplodeReserved::~ExplodeReserved() = default;

bool ExplodeReserved::init_(sead::Heap* heap) {
    return StopASPlay::init_(heap);
}

void ExplodeReserved::enter_(ksys::act::ai::InlineParamPack* params) {
    StopASPlay::enter_(params);

    if (auto* body = mActor->getMainBody()) {
        body->setContactLayer(ksys::phys::ContactLayer::EntityNoHit);
        body->setGravityFactor(0.0f);
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }

    mActor->setFlag(ksys::act::Actor::ActorFlag::IsReserved, true);
}

// NON_MATCHING: the actor and physics pointers are cached in different registers across the
// name-lookup calls, so the stack frame and register saves differ.
void ExplodeReserved::leave_() {
    StopASPlay::leave_();

    auto* actor = mActor;
    if (auto* body = actor->getMainBody()) {
        auto* physics = actor->getPhysics();
        const s32 set_idx = physics->findBodyGroupIndexByName(uking::act::getStr_Body());
        auto* body_set = physics->getRigidBodySet(set_idx);
        const s32 body_idx = body_set->findBodyIndexByHavokName(body->getHkBodyName());

        const auto& param =
            actor->getParam()->getRes().mPhysics->getParamSet().getRigidBodySet(set_idx);
        const auto& rigid_body_param = param.rigid_bodies[body_idx];

        body->setContactLayerAndGroundHit(rigid_body_param.getContactLayer(),
                                          rigid_body_param.getGroundHit());
        body->setGravityFactor(1.0f);
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
    }

    actor->setFlag(ksys::act::Actor::ActorFlag::IsReserved, false);
}

void ExplodeReserved::loadParams_() {
    StopASPlay::loadParams_();
}

void ExplodeReserved::calc_() {
    StopASPlay::calc_();
    mActor->requestUpdate();
}

}  // namespace uking::action
