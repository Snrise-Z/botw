#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The request that an action submits to the camera actor so that it switches to a camera pack.
/// It carries the name of the pack, the priority of the request and the actor that requested it.
class CameraPackRequestArg {
public:
    /// Creates a request with an empty camera pack name, the lowest priority and no linked actor.
    /// The body (0x7100791b1c) has not been decompiled yet; only its signature is known.
    CameraPackRequestArg();

    /// Clears the pack name and requesting actor, and restores the lowest priority.
    void reset();

    // 0x00
    sead::FixedSafeString<64> mName;
    // 0x58
    /// The request with the highest priority wins.
    s32 mCameraPriority = -1;
    // 0x60
    ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(CameraPackRequestArg, 0x70);

}  // namespace uking::act
