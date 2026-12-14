#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// List of "parts" actors (e.g. carried items) belonging to an NPC.
/// The class name is inferred, and its methods have not been decompiled yet.
class PartsActorList : public ksys::act::ActorParts {
public:
    /// The body (0x7100d3cd74) has not been decompiled yet; only its signature is known.
    explicit PartsActorList(ksys::act::Actor* owner);
    /// The body (0x7100d3cd84) has not been decompiled yet; only its signature is known.
    ~PartsActorList();

private:
    /* 0x18 */ ksys::act::Actor* mOwner;
};
KSYS_CHECK_SIZE_NX150(PartsActorList, 0x20);

}  // namespace uking::act
