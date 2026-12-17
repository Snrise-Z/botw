#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace ksys::reaction {

/// Base class for contact reaction units.
class ContactReactionUnitBaseMaybe {
    SEAD_RTTI_BASE(ContactReactionUnitBaseMaybe)
public:
    struct CreateArg {
        act::Actor* actor;
        u32 id;
    };

    explicit ContactReactionUnitBaseMaybe(const CreateArg& arg);
    virtual ~ContactReactionUnitBaseMaybe() = default;

    /// One-time setup of the unit; @a heap is the heap the unit lives on.
    virtual bool init(sead::Heap* heap) { return true; }
    virtual void calc() {}
    virtual void preCalc() {}
    virtual void postCalc() {}
    /// Called before init() when the unit is created.
    virtual void preInit() {}
    /// Called when the owning actor sleeps or is stasised; stops the unit's reactions.
    virtual void reset() {}
    /// Called once before the owning actor is deleted.
    virtual void preDelete() {}

protected:
    /* 0x08 */ act::Actor* mActor;
    /// Identifier of this unit within the owning actor's reaction units.
    /* 0x10 */ u16 mId;
};

}  // namespace ksys::reaction
