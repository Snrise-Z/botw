#pragma once

#include "Game/Actor/actActorLink.h"

namespace uking {

class ActorLinkEx : public ActorLink {
    SEAD_RTTI_OVERRIDE(ActorLinkEx, ActorLink)
public:
    ActorLinkEx() = default;
    ~ActorLinkEx() override = default;
};
KSYS_CHECK_SIZE_NX150(ActorLinkEx, 0x18);

}  // namespace uking
