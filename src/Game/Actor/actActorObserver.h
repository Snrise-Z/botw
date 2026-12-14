#pragma once

#include "Game/Actor/actActorObserverBase.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

/// Observer that can additionally observe actors through an accessor.
class ActorObserver : public ActorObserverBase {
public:
    explicit ActorObserver(ksys::act::ai::ActionBase* owner);
    ~ActorObserver() override = default;

    virtual bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual bool shouldIgnoreBody(const ksys::phys::RigidBody* body);
};
KSYS_CHECK_SIZE_NX150(ActorObserver, 0x18);

}  // namespace uking::act
