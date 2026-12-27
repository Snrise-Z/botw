#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

class ActorUnit;

/// An intrusive list of units that belong to an actor and are notified whenever the actor
/// enters its calc state, updates its animation state or finishes its calc.
class ActorUnitList {
public:
    explicit ActorUnitList(ksys::act::Actor* owner) : mOwner(owner) {}

    virtual ~ActorUnitList() = default;

    void append(ActorUnit* unit);
    /// Unlinks a registered unit without destroying it (0x71006cee9c).
    void remove(ActorUnit* unit);
    void clear();

    /// Callbacks may change the links but must keep the current unit alive until we read mNext.
    void update();

private:
    /* 0x08 */ ksys::act::Actor* mOwner;
    /* 0x10 */ ActorUnit* mHead = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorUnitList, 0x18);

/// An actor update callback that can be registered in at most one list.
class ActorUnit {
    SEAD_RTTI_BASE(ActorUnit)
public:
    virtual ~ActorUnit() {
        if (mList)
            mList->remove(this);
    }
    virtual void calc(ksys::act::Actor* actor) = 0;

    bool isRegistered() const { return mList != nullptr; }

private:
    friend class ActorUnitList;
    /* 0x08 */ ActorUnit* mPrev = nullptr;
    /* 0x10 */ ActorUnit* mNext = nullptr;
    /* 0x18 */ ActorUnitList* mList = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorUnit, 0x20);

}  // namespace uking::act
