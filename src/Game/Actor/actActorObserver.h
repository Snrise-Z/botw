#pragma once

#include "Game/Actor/actActorObserverBase.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
class BaseProcAccessor;
}  // namespace ksys::act

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

/// Acquires the actor of the rigid body `body` into `accessor`, unless the body has no
/// PhysicsUserTag.
void getCollidedActorMaybe(ksys::act::BaseProcAccessor* accessor, ksys::phys::RigidBody* body);

/// Returns whether `body` belongs to the player and is not its "SensorForArea" body.
bool isPlayerBodyOtherThanAreaSensor(const ksys::phys::RigidBody* body);

/// Observer that can additionally observe actors through an accessor.
class ActorObserver : public ActorObserverBase {
public:
    explicit ActorObserver(ksys::act::ai::ActionBase* owner);
    ~ActorObserver() override = default;

    virtual bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual bool shouldIgnoreBody(const void* body);

    bool observeCollisionBody(const CollisionBodyIterator& body) override;
    bool observeContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) override;
    bool isValidCollisionBody(const CollisionBodyIterator& body) override;
    bool isValidContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) override;
    bool isCollisionBodyActorInCollisionRange(const CollisionBodyIterator& body,
                                              const CollisionBodyIterator& begin,
                                              const CollisionBodyIterator& end) override;
    bool
    isCollisionBodyActorInContactRange(const CollisionBodyIterator& body,
                                       const ksys::phys::ContactPointInfo::Iterator& begin,
                                       const ksys::phys::ContactPointInfo::Iterator& end) override;
    bool
    isContactPointActorInContactRange(const ksys::phys::ContactPointInfo::Iterator& point,
                                      const ksys::phys::ContactPointInfo::Iterator& begin,
                                      const ksys::phys::ContactPointInfo::Iterator& end) override;
    bool isContactPointActorInCollisionRange(const ksys::phys::ContactPointInfo::Iterator& point,
                                             const CollisionBodyIterator& begin,
                                             const CollisionBodyIterator& end) override;

protected:
    /// Returns whether the actor accessed by `accessor` is among the colliding bodies in
    /// [begin, end).
    bool isActorInCollisionRange(ksys::act::ActorLinkConstDataAccess* accessor,
                                 const CollisionBodyIterator& begin,
                                 const CollisionBodyIterator& end);

    /// Returns whether the actor accessed by `accessor` is among the contact points in
    /// [begin, end).
    bool isActorInContactRange(ksys::act::ActorLinkConstDataAccess* accessor,
                               const ksys::phys::ContactPointInfo::Iterator& begin,
                               const ksys::phys::ContactPointInfo::Iterator& end);
};
KSYS_CHECK_SIZE_NX150(ActorObserver, 0x18);

}  // namespace uking::act
