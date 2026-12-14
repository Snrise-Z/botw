#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProcHandle;
}  // namespace ksys::act

namespace ksys::evt {

/// Describes the actor that an event actor requests from the actor creator, and receives the
/// handle and the actor that were produced.
struct ActorCreateArg {
    /// The kind of actor that requestCreateActor resolved the request to.
    s32 create_type;                        // 0x00
    act::BaseProcHandle* handle = nullptr;  // 0x08
    act::Actor* actor = nullptr;            // 0x10
};
KSYS_CHECK_SIZE_NX150(ActorCreateArg, 0x18);

}  // namespace ksys::evt
