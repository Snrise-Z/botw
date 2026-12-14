#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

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

    virtual bool m4() { return true; }
    virtual void calc() {}
    virtual void m6() {}
    virtual void m7() {}
    virtual void m8() {}
    virtual void m9() {}
    virtual void m10() {}

protected:
    /* 0x08 */ act::Actor* mActor;
    /// Identifier of this unit within the owning actor's reaction units.
    /* 0x10 */ u16 mId;
};

}  // namespace ksys::reaction
