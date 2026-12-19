#include "Game/Actor/actActorObserver.h"

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

bool isPlayerBodyOtherThanAreaSensor(const ksys::phys::RigidBody* body) {
    auto* tag = body->getUserTag();
    if (!tag)
        return false;
    const sead::RuntimeTypeInfo::Interface* type_info =
        ksys::act::PhysicsUserTag::getRuntimeTypeInfoStatic();
    if (!tag->checkDerivedRuntimeTypeInfo(type_info))
        return false;

    auto* player_tag = static_cast<ksys::act::PhysicsUserTag*>(tag);
    ksys::act::ActorLinkConstDataAccess accessor;
    player_tag->acquireActor(&accessor);
    if (!accessor.hasProc() || !accessor.isPlayerProfile())
        return false;

    return body->getHkBodyName() != "SensorForArea";
}

ActorObserver::ActorObserver(ksys::act::ai::ActionBase* owner) : ActorObserverBase(owner) {}

bool ActorObserver::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    return false;
}

bool ActorObserver::observeCollisionBody(const CollisionBodyIterator& body) {
    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, body.body->bodies[1]);
    return observeActor(&collided_actor);
}

bool ActorObserver::observeContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) {
    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, point.getPoint()->body_b);
    return observeActor(&collided_actor);
}

bool ActorObserver::isValidCollisionBody(const CollisionBodyIterator& body) {
    if (shouldIgnoreBody(body.body->bodies[1]))
        return false;

    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, body.body->bodies[1]);
    return collided_actor.hasProc();
}

bool ActorObserver::isValidContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) {
    if (shouldIgnoreBody(point.getPoint()->body_b))
        return false;

    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, point.getPoint()->body_b);
    return collided_actor.hasProc();
}

bool ActorObserver::isCollisionBodyActorInCollisionRange(const CollisionBodyIterator& body,
                                                         const CollisionBodyIterator& begin,
                                                         const CollisionBodyIterator& end) {
    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, body.body->bodies[1]);
    return isActorInCollisionRange(&collided_actor, begin, end);
}

bool ActorObserver::isCollisionBodyActorInContactRange(
    const CollisionBodyIterator& body, const ksys::phys::ContactPointInfo::Iterator& begin,
    const ksys::phys::ContactPointInfo::Iterator& end) {
    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, body.body->bodies[1]);
    return isActorInContactRange(&collided_actor, begin, end);
}

bool ActorObserver::isContactPointActorInContactRange(
    const ksys::phys::ContactPointInfo::Iterator& point,
    const ksys::phys::ContactPointInfo::Iterator& begin,
    const ksys::phys::ContactPointInfo::Iterator& end) {
    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, point.getPoint()->body_b);
    return isActorInContactRange(&collided_actor, begin, end);
}

bool ActorObserver::isContactPointActorInCollisionRange(
    const ksys::phys::ContactPointInfo::Iterator& point, const CollisionBodyIterator& begin,
    const CollisionBodyIterator& end) {
    ksys::act::ActorLinkConstDataAccess collided_actor;
    getCollidedActorMaybe(&collided_actor, point.getPoint()->body_b);
    return isActorInCollisionRange(&collided_actor, begin, end);
}

bool ActorObserver::isActorInCollisionRange(ksys::act::ActorLinkConstDataAccess* accessor,
                                            const CollisionBodyIterator& begin,
                                            const CollisionBodyIterator& end) {
    for (CollisionBodyIterator it = begin; it.body != end.body;
         it.body = it.info->getCollidingBodies().next(it.body)) {
        if (shouldIgnoreBody(it.body->bodies[1]))
            continue;

        bool has_proc;
        {
            ksys::act::ActorLinkConstDataAccess collided_actor;
            getCollidedActorMaybe(&collided_actor, it.body->bodies[1]);
            has_proc = collided_actor.hasProc();
        }
        if (!has_proc)
            continue;

        bool same;
        {
            ksys::act::ActorLinkConstDataAccess collided_actor;
            getCollidedActorMaybe(&collided_actor, it.body->bodies[1]);
            same = accessor->hasProc(collided_actor);
        }
        if (same)
            return true;
    }
    return false;
}

bool ActorObserver::isActorInContactRange(ksys::act::ActorLinkConstDataAccess* accessor,
                                          const ksys::phys::ContactPointInfo::Iterator& begin,
                                          const ksys::phys::ContactPointInfo::Iterator& end) {
    for (auto it = begin; it != end; ++it) {
        if (shouldIgnoreBody(it.getPoint()->body_b))
            continue;

        bool has_proc;
        {
            ksys::act::ActorLinkConstDataAccess collided_actor;
            getCollidedActorMaybe(&collided_actor, it.getPoint()->body_b);
            has_proc = collided_actor.hasProc();
        }
        if (!has_proc)
            continue;

        bool same;
        {
            ksys::act::ActorLinkConstDataAccess collided_actor;
            getCollidedActorMaybe(&collided_actor, it.getPoint()->body_b);
            same = accessor->hasProc(collided_actor);
        }
        if (same)
            return true;
    }
    return false;
}

bool ActorObserver::shouldIgnoreBody(const void* body) {
    if (!body)
        return false;
    return isPlayerBodyOtherThanAreaSensor(static_cast<const ksys::phys::RigidBody*>(body));
}

}  // namespace uking::act
