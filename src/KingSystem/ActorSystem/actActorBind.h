#pragma once

#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

/// Binds some object to an actor through a BaseProcLink.
class ActorBind {
    SEAD_RTTI_BASE(ActorBind)
public:
    ActorBind();
    virtual ~ActorBind() = default;

    BaseProcLink& getLink() { return mLink; }
    const BaseProcLink& getLink() const { return mLink; }

    /// Returns the actor this bind is attached to if it is still valid, or null. (0x7100d3c5e0)
    Actor* getBoundActorMaybe(Actor* fallback);

    /// Overrides the caller used for the link's access check, not the actor it resolves to.
    void setAccessingProcOverride(BaseProc* proc) { mAccessingProcOverride = proc; }

protected:
    virtual void update(sead::Matrix34f* mtx) {}
    virtual bool updateAfterWorldMatrix(Actor* actor) { return false; }
    virtual bool isBoneBind() { return false; }
    virtual bool isMultiBoneBind() { return false; }
    virtual bool isOffsetBind() { return false; }
    virtual void onActorAssigned(Actor* actor) {}

public:
    /// Invalidates the key this bind info is using.
    virtual void resetKey(BaseProcLink* link);

protected:
    /// The BaseProc this object is bound to.
    /* 0x08 */ BaseProcLink mLink;

public:
    /// When set, binds that compute a model matrix also push it to the bound actor's physics.
    /* 0x18 */ bool mSyncPhysicsMtx = true;

protected:
    /* 0x20 */ BaseProc* mAccessingProcOverride = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorBind, 0x28);

}  // namespace ksys::act
