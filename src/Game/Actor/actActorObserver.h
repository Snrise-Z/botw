#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
namespace ai {
class ActionBase;
}  // namespace ai
}  // namespace ksys::act

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
}  // namespace ksys::phys

namespace uking::act {

/// Base class for objects that observe actors entering/leaving an area or colliding with a body.
class ActorObserverBase {
public:
    explicit ActorObserverBase(ksys::act::ai::ActionBase* owner);
    virtual ~ActorObserverBase() = default;

    virtual void preObserve();
    virtual bool observeCollisionBody(ksys::phys::CollisionInfo* info);
    virtual bool observeContactPoint(ksys::phys::ContactPointInfo* info);
    virtual void postObserve();
    virtual u32 getContactLayers() const;
    virtual bool isValidCollisionBody(ksys::phys::CollisionInfo* info);
    virtual bool isValidContactPoint(ksys::phys::ContactPointInfo* info);
    virtual bool isCollisionBodyActorInCollisionRange(ksys::phys::CollisionInfo* info,
                                                      const void* a, const void* b);
    virtual bool isCollisionBodyActorInContactRange(ksys::phys::CollisionInfo* info, const void* a,
                                                    const void* b);
    virtual bool isContactPointActorInContactRange(ksys::phys::ContactPointInfo* info,
                                                   const void* a, const void* b);
    virtual bool isContactPointActorInCollisionRange(ksys::phys::ContactPointInfo* info,
                                                     const void* a, const void* b);
    virtual bool shouldSkipCollisionBodyForPreviousAreas(ksys::phys::CollisionInfo* info,
                                                         s32 prev_area_col);
    virtual bool shouldSkipContactPointForPreviousAreas(ksys::phys::ContactPointInfo* info,
                                                        s32 prev_area_col);

protected:
    ksys::act::ai::ActionBase* mOwner;  // 0x8
    u8 _10;                             // 0x10
    u8 _11;                             // 0x11
};
KSYS_CHECK_SIZE_NX150(ActorObserverBase, 0x18);

/// Actor observer that also supports observing actors through an accessor.
class ActorObserver : public ActorObserverBase {
public:
    explicit ActorObserver(ksys::act::ai::ActionBase* owner);
    ~ActorObserver() override = default;

    virtual bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual bool shouldIgnoreBody(const void* body);
};
KSYS_CHECK_SIZE_NX150(ActorObserver, 0x18);

}  // namespace uking::act
