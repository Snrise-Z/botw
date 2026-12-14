#pragma once

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The part of the camera state that tracks the actor the camera is currently linked to.
///
/// Only the members needed by the camera AI/action code are modelled so far; the region after
/// the linked actor target is left unnamed.
class CameraControlBlock {
public:
    /// Copies the currently linked actor target into the latched target slot.
    void latchLinkedActorTarget();
    /// Clears the latched actor target.
    void clearLatchedActorTarget();

    ksys::act::BaseProcLink& getLinkedActorTarget() { return mLinkedActorTarget; }
    const ksys::act::BaseProcLink& getLinkedActorTarget() const { return mLinkedActorTarget; }

private:
    // 0x000
    u8 _0[0x230];
    // 0x230
    ksys::act::BaseProcLink mLinkedActorTarget;
    // 0x240
    u8 _240[0x4f0];
};
KSYS_CHECK_SIZE_NX150(CameraControlBlock, 0x730);

}  // namespace uking::act
