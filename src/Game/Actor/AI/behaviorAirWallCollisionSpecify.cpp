#include "Game/Actor/AI/behaviorAirWallCollisionSpecify.h"

#include "Game/Actor/Area/actAirWall.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"

namespace uking::behavior {

AirWallCollisionSpecify::AirWallCollisionSpecify(const InitArg& arg)
    : Behavior(arg), mDelegate(this, &AirWallCollisionSpecify::setUpColBodyHitEntities),
      mAppliedCollisionType(3) {}

void AirWallCollisionSpecify::setUpColBodyHitEntities(ksys::phys::RigidBody* body) {
    u32 mask = ksys::phys::orEntityGroundHitMask(0, ksys::phys::GroundHit::NPC);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Animal);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Camera);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitPlayer);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::AttackHitEnemy);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Arrow);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Bomb);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Magnet);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::CameraBody);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::IK);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::Grudge);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::MovingTrolley);
    mask = ksys::phys::orEntityGroundHitMask(mask, ksys::phys::GroundHit::LineOfSight);
    body->setGroundHitMask(body->getContactLayer(), mask);

    body->enableContactLayer(ksys::phys::ContactLayer::EntityObject);
    body->enableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityGroundObject);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityRope);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityTree);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
    body->enableContactLayer(ksys::phys::ContactLayer::EntityHitOnlyGround);
}

void AirWallCollisionSpecify::setUpColBodyGroundHit2Only(ksys::phys::RigidBody* body) {
    const u32 mask = ksys::phys::orEntityGroundHitMask(0, ksys::phys::GroundHit::NPC);
    body->setGroundHitMask(body->getContactLayer(), mask);
}

void AirWallCollisionSpecify::enter() {
    mAppliedCollisionType = 3;

    bool has_override = false;
    switch (*mCollisionType_m) {
    case 1:
        mDelegate.setFunction(&AirWallCollisionSpecify::setUpColBodyHitEntities);
        has_override = true;
        break;
    case 2:
        mDelegate.setFunction(&AirWallCollisionSpecify::setUpColBodyGroundHit2Only);
        has_override = true;
        break;
    case 3:
        return;
    }

    if (mActor == nullptr)
        return;
    if (auto* air_wall = sead::DynamicCast<uking::act::AirWall>(mActor)) {
        air_wall->setColBodySetupOverride(has_override ? &mDelegate : nullptr);
        mAppliedCollisionType = *mCollisionType_m;
    }
}

void AirWallCollisionSpecify::calc() {
    if (mAppliedCollisionType == *mCollisionType_m)
        return;

    bool has_override = false;
    switch (*mCollisionType_m) {
    case 1:
        mDelegate.setFunction(&AirWallCollisionSpecify::setUpColBodyHitEntities);
        has_override = true;
        break;
    case 2:
        mDelegate.setFunction(&AirWallCollisionSpecify::setUpColBodyGroundHit2Only);
        has_override = true;
        break;
    }

    if (mActor == nullptr)
        return;
    if (auto* air_wall = sead::DynamicCast<uking::act::AirWall>(mActor)) {
        air_wall->setColBodySetupOverride(has_override ? &mDelegate : nullptr);
        mAppliedCollisionType = *mCollisionType_m;
    }
}

void AirWallCollisionSpecify::loadParams() {
    getMapUnitParam(&mCollisionType_m, "AirWallCollision");
}

}  // namespace uking::behavior
