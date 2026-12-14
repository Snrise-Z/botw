#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// List of "parts" actors (e.g. carried items) belonging to an NPC.
class PartsActorList : public ksys::act::ActorParts {
public:
    explicit PartsActorList(ksys::act::Actor* owner);
    ~PartsActorList();

private:
    /* 0x18 */ ksys::act::Actor* mOwner;
};
KSYS_CHECK_SIZE_NX150(PartsActorList, 0x20);

}  // namespace uking::act
