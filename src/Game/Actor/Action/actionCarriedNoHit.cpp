#include "Game/Actor/Action/actionCarriedNoHit.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

CarriedNoHit::CarriedNoHit(const InitArg& arg) : Carried(arg) {}

CarriedNoHit::~CarriedNoHit() = default;

void CarriedNoHit::enter_(ksys::act::ai::InlineParamPack* params) {
    Carried::enter_(params);
    if (auto* body = mActor->getMainBody())
        body->setContactLayerAndGroundHit(ksys::phys::ContactLayer::EntityNoHit,
                                          ksys::phys::GroundHit::HitAll);
    uking::act::removeTgtRigidBodiesFromWorld(mActor);
}

void CarriedNoHit::leave_() {
    Carried::leave_();
    if (auto* body = mActor->getMainBody()) {
        if (auto* physics = mActor->getPhysics())
            physics->resetRigidBodyParam(body);
    }
    uking::act::addTgtRigidBodiesToWorld(mActor);
}

}  // namespace uking::action
