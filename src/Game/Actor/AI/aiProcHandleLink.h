#pragma once

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// A handle for an actor that is being created together with the link it is acquired into once
/// the actor is ready.
struct ProcHandleLink {
    /* 0x00 */ ksys::act::BaseProcHandle mHandle;
    /* 0x10 */ ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(ProcHandleLink, 0x20);

}  // namespace uking::ai
