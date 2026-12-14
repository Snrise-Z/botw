#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// A link to a child actor that is standing on a board. The state is advanced by the messages
/// that are exchanged with the linked actor.
struct ChildActorLink {
    ChildActorLink() : mState(0) {}

    /* 0x00 */ ksys::act::BaseProcLink mProcLink;
    /* 0x10 */ s32 mState;
};
KSYS_CHECK_SIZE_NX150(ChildActorLink, 0x18);

}  // namespace uking::action
