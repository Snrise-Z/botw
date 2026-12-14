#pragma once

#include "Game/Actor/Camera/actCameraPose.h"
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

    /// The pose the camera is currently driven to by the event camera actions.
    CameraPose& getPose() { return mPose; }
    const CameraPose& getPose() const { return mPose; }

private:
    // 0x000
    u8 _0[0x230];
    // 0x230
    ksys::act::BaseProcLink mLinkedActorTarget;
    // 0x240
    u8 _240[0x15c];
    // 0x39c
    CameraPose mPose;
    // 0x3e4
    u8 _3e4[0x34c];
};
KSYS_CHECK_SIZE_NX150(CameraControlBlock, 0x730);

}  // namespace uking::act
