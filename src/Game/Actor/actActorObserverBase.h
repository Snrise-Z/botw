#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
namespace ai {
class ActionBase;
}  // namespace ai
class ActorLinkConstDataAccess;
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

    /// Returns the index of the area collision the actor is currently in, or -1 if there is none.
    /// @param prev_area_col The previous result, used to continue iterating over the areas.
    s32 getAreaCol(ksys::act::ActorLinkConstDataAccess* accessor, s32 prev_area_col);

    virtual bool observeCollisionBody(ksys::phys::CollisionInfo* info);
    virtual bool observeContactPoint(ksys::phys::ContactPointInfo* info);
    virtual void postObserve();
    virtual const sead::Buffer<ObserverContactLayer>* getContactLayers() const;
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

}  // namespace uking::act
