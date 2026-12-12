#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}  // namespace ksys

namespace ksys::act {
namespace ai {
class ActionBase;
}  // namespace ai
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Points at one of the colliding bodies tracked by a collision info and keeps the collision
/// info locked for as long as the iterator is alive. Copying an iterator locks the info again.
class CollisionBodyIterator {
public:
    CollisionBodyIterator() = default;
    CollisionBodyIterator(ksys::phys::CollisionInfo* info, ksys::phys::CollidingBodies* body)
        : info(info), body(body) {
        if (info)
            info->lock();
    }
    CollisionBodyIterator(const CollisionBodyIterator& other) : info(other.info), body(other.body) {
        if (info)
            info->lock();
    }
    CollisionBodyIterator& operator=(const CollisionBodyIterator&) = delete;
    ~CollisionBodyIterator() {
        if (info)
            info->unlock();
    }

    ksys::phys::CollisionInfo* info = nullptr;
    ksys::phys::CollidingBodies* body = nullptr;
};

/// Base class for objects that observe actors entering/leaving an area or colliding with a body.
class ActorObserverBase {
public:
    explicit ActorObserverBase(ksys::act::ai::ActionBase* owner);
    virtual ~ActorObserverBase() = default;

    virtual void preObserve();

    /// Observes the actors that the owner may interact with.
    void observe();

    /// Returns the index of the area collision the actor is currently in, or -1 if there is none.
    /// @param prev_area_col The previous result, used to continue iterating over the areas.
    s32 getAreaCol(ksys::act::ActorLinkConstDataAccess* accessor, s32 prev_area_col);

    virtual bool observeCollisionBody(const CollisionBodyIterator& body);
    virtual bool observeContactPoint(const ksys::phys::ContactPointInfo::Iterator& point);
    virtual void postObserve();
    virtual const sead::Buffer<ObserverContactLayer>* getContactLayers() const;
    virtual bool isValidCollisionBody(const CollisionBodyIterator& body);
    virtual bool isValidContactPoint(const ksys::phys::ContactPointInfo::Iterator& point);
    virtual bool isCollisionBodyActorInCollisionRange(const CollisionBodyIterator& body,
                                                      const CollisionBodyIterator& begin,
                                                      const CollisionBodyIterator& end);
    virtual bool
    isCollisionBodyActorInContactRange(const CollisionBodyIterator& body,
                                       const ksys::phys::ContactPointInfo::Iterator& begin,
                                       const ksys::phys::ContactPointInfo::Iterator& end);
    virtual bool
    isContactPointActorInContactRange(const ksys::phys::ContactPointInfo::Iterator& point,
                                      const ksys::phys::ContactPointInfo::Iterator& begin,
                                      const ksys::phys::ContactPointInfo::Iterator& end);
    virtual bool
    isContactPointActorInCollisionRange(const ksys::phys::ContactPointInfo::Iterator& point,
                                        const CollisionBodyIterator& begin,
                                        const CollisionBodyIterator& end);
    virtual bool shouldSkipCollisionBodyForPreviousAreas(const CollisionBodyIterator& body,
                                                         s32 prev_area_col);
    virtual bool
    shouldSkipContactPointForPreviousAreas(const ksys::phys::ContactPointInfo::Iterator& point,
                                           s32 prev_area_col);

    /// Sends the contact layers to the actors in the area the owner is currently in.
    void sendContactLayers();

    /// Resets the state that tracks whether the contact layers were sent.
    void enterAndResetContactLayersSent();

    /// Logs the position of the owner's actor if it is not linked to an area collision.
    void reportMissingAreaColLink();

    /// Handles a message. Returns whether the message was handled.
    bool handleMessage(const ksys::Message* message);

protected:
    ksys::act::ai::ActionBase* mOwner;  // 0x8
    /// Whether the contact layers were already sent.
    u8 mContactLayersSent = 0;  // 0x10
    /// Whether the contact layers must be sent again.
    u8 mShouldResendContactLayers = 0;  // 0x11
};
KSYS_CHECK_SIZE_NX150(ActorObserverBase, 0x18);

}  // namespace uking::act
