#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// An intrusive list of units that belong to an actor and are notified whenever the actor
/// enters its calc state, updates its animation state or finishes its calc.
class ActorUnitList {
public:
    explicit ActorUnitList(ksys::act::Actor* owner) : mOwner(owner) {}

    virtual ~ActorUnitList() = default;

    /// Notifies every unit in the list that the owner finished calculating.
    void update();

private:
    /* 0x08 */ ksys::act::Actor* mOwner;
    /* 0x10 */ void* mHead{};
};
KSYS_CHECK_SIZE_NX150(ActorUnitList, 0x18);

}  // namespace uking::act
