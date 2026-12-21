#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::act {
class ActorBodyHitList;
}

namespace ksys::act {

class ActorParam;

/// Collects and stores the contacts of an actor. Only the parts that are needed so far are
/// modelled here.
class ActorContactCollector {
    SEAD_RTTI_BASE(ActorContactCollector)
public:
    ActorContactCollector();
    virtual ~ActorContactCollector();

    /// Initialises the collector for the actor described by @a param (or the actor's own
    /// parameters if @a param is null).
    virtual bool init(sead::Heap* heap, ActorParam* param);
    virtual void reset();
    virtual void free();

    uking::act::ActorBodyHitList* getBodyHitList() const { return mBodyHitList; }

private:
    /* 0x08 */ u8 _8[0x20 - 0x08];
    /* 0x20 */ uking::act::ActorBodyHitList* mBodyHitList{};
    /* 0x28 */ u8 _28[0x48 - 0x28];
};
KSYS_CHECK_SIZE_NX150(ActorContactCollector, 0x48);

}  // namespace ksys::act
