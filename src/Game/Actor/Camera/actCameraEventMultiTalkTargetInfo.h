#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Describes an actor that a multi-talk camera event should focus on: the "ActorSpecify"
/// parameter value and the actor's name and unique name.
struct CameraEventMultiTalkTargetInfo {
    // 0x00
    const s32* mActorSpecify = nullptr;
    // 0x08
    sead::SafeString mName;
    // 0x18
    sead::SafeString mUniqueName;
};
KSYS_CHECK_SIZE_NX150(CameraEventMultiTalkTargetInfo, 0x28);

}  // namespace uking::act
