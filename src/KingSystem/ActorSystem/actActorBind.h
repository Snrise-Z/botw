#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Binds some object to an actor through a BaseProcLink.
class ActorBind {
    SEAD_RTTI_BASE(ActorBind)
public:
    ActorBind();
    virtual ~ActorBind() = default;

    BaseProcLink& getLink() { return mLink; }
    const BaseProcLink& getLink() const { return mLink; }

protected:
    /* 0x08 */ BaseProcLink mLink;
    /* 0x18 */ bool _18 = true;
    /* 0x20 */ void* _20 = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorBind, 0x28);

}  // namespace ksys::act
