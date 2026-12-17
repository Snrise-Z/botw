#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/AS/ASEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::as {

/// A fixed-size list of animation sequence events, as filled by ASList::collectASEvents.
struct ASEventList {
    sead::SafeArray<ASEvent, 16> mEvents;  // 0x000
    s32 mCount;                            // 0x180
};
KSYS_CHECK_SIZE_NX150(ASEventList, 0x188);

}  // namespace ksys::as
