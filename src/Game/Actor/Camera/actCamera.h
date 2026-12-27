#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/Camera/actCameraControlBlock.h"
#include "Game/Actor/Camera/actCameraSnapshotState.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

class CameraAccessor;

/// The camera actor. Only the parts used by the camera AI/action code are modelled so far.
class Camera : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Camera, ksys::act::Actor)
public:
    CameraSnapshotState& getSnapshotState() { return mSnapshotState; }
    const CameraSnapshotState& getSnapshotState() const { return mSnapshotState; }

    CameraControlBlock& getControlBlock() { return mControlBlock; }
    const CameraControlBlock& getControlBlock() const { return mControlBlock; }

    /// Requests the camera to use the pack with the highest priority.
    void applyHighestPriorityCameraPackRequest();

    /// Returns the name of the camera pack the camera is currently using, or the name of the
    /// default pack when no pack has been requested.
    const char* getCameraPackNameMaybe() const;

    /// Sets the turn parameters the sand seal camera follows from @a turn_param.
    static void setSunazarashiTurnParam(const ksys::act::ActorLinkConstDataAccess& accessor,
                                        void* turn_param);

    /// Requests the camera pack described by @a arg from the camera actor that @a accessor
    /// accesses. Does nothing if there is no such camera actor.
    static void requestCameraPack(const ksys::act::ActorLinkConstDataAccess& accessor, void* arg);

    /// Stores the matrix and the water remains position @a pos that the camera actor accessed by
    /// @a accessor uses to draw the water remains effect.
    /// The body (0x710079a4ac) has not been decompiled yet; only its signature is known.
    static void setWaterRemainsData(const ksys::act::ActorLinkConstDataAccess& accessor, void* mtx,
                                    void* pos);

    /// Resets the look-at camera so that it looks at the player again.
    void resetLookAtToPlayer();

    /// Writes the address of the per-core message argument slot to @p out, or null if @p out is
    /// null. The body (0x7100795f40) has not been decompiled yet; only its signature is known.
    void getPerCoreMsgArgSlot(f32** out);

private:
    // 0x840
    u8 _840[0x20];
    // 0x860
    CameraControlBlock mControlBlock;
    // 0xf90
    CameraSnapshotState mSnapshotState;
};

/// Returns the camera actor the given accessor is attached to, if any.
Camera* getCamera(CameraAccessor* accessor);

/// Name of the camera pack that is used when the camera has no pack request.
extern const char* sDefaultCameraPackName;

/// Camera pack name used instead of #sDefaultCameraPackName while the player is indoors.
extern const char* sDefaultIndoorCameraPackName;

/// Commits the camera state offsets computed by the event camera actions to the camera state.
void commitCameraStateOffsets(Camera* camera);

/// Returns the camera actor that is used as a reference for the polar coordinate camera, if any.
Camera* getCameraActor(CameraAccessor* accessor);

/// Checks whether the given camera snapshot state is valid.
bool isCameraSnapshotValidMaybe(const CameraSnapshotState* state);

}  // namespace uking::act
