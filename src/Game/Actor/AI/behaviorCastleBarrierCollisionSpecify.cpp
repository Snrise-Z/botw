#include "Game/Actor/AI/behaviorCastleBarrierCollisionSpecify.h"
#include "Game/Actor/Area/actAirWall.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

CastleBarrierCollisionSpecify::CastleBarrierCollisionSpecify(const InitArg& arg)
    : Behavior(arg), mDelegate(this, &CastleBarrierCollisionSpecify::clearGroundHitMask) {}

void CastleBarrierCollisionSpecify::clearGroundHitMask(ksys::phys::RigidBody* body) {
    body->setGroundHitMask(body->getContactLayer(), 0);
}

bool CastleBarrierCollisionSpecify::init_(sead::Heap* heap) {
    mDelegate.setFunction(&CastleBarrierCollisionSpecify::clearGroundHitMask);
    return true;
}

void CastleBarrierCollisionSpecify::enter() {
    if (!mActor)
        return;
    if (auto* air_wall = sead::DynamicCast<act::AirWall>(mActor))
        air_wall->setColBodySetupOverride(&mDelegate);
}

void CastleBarrierCollisionSpecify::leave() {
    if (!mActor)
        return;
    if (auto* air_wall = sead::DynamicCast<act::AirWall>(mActor))
        air_wall->setColBodySetupOverride(nullptr);
}

}  // namespace uking::behavior
