#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// A reference to an actor that was spawned by another actor's AI.
class ActorLink {
    SEAD_RTTI_BASE(ActorLink)
public:
    ActorLink() = default;
    virtual ~ActorLink() = default;

    bool hasProc() const { return mProcLink.hasProc(); }

    // 0x8
    ksys::act::BaseProcLink mProcLink;
};
KSYS_CHECK_SIZE_NX150(ActorLink, 0x18);

class ActorLinkEx : public ActorLink {
    SEAD_RTTI_OVERRIDE(ActorLinkEx, ActorLink)
public:
    ActorLinkEx() = default;
    ~ActorLinkEx() override = default;
};
KSYS_CHECK_SIZE_NX150(ActorLinkEx, 0x18);

}  // namespace uking
