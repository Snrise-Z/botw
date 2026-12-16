#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::evt {

/// The actor that was found by ActorBase::findActorInWorld(), and how the search ended.
struct ActorSearchResult {
    /// The actor that was found; null when no actor was found.
    act::Actor* actor = nullptr;  // 0x00
    /// 0 = found, 1 = searching, 2 = not found.
    s32 status = 1;  // 0x08
};
KSYS_CHECK_SIZE_NX150(ActorSearchResult, 0x10);

}  // namespace ksys::evt
