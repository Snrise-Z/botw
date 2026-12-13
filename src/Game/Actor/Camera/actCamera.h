#pragma once

#include <basis/seadTypes.h>

namespace uking::act {

class CameraAccessor;

/// A snapshot of the camera control state that can be saved and restored.
struct CameraSnapshotState {
    // 0x00
    u8 _0[0x38];
    // 0x38
    s32 mState;
};

/// The camera actor. Only the parts used by the camera AI/action code are modelled so far.
class Camera {
public:
    CameraSnapshotState& getSnapshotState() { return mSnapshotState; }
    const CameraSnapshotState& getSnapshotState() const { return mSnapshotState; }

private:
    // 0x000
    u8 _0[0xf90];
    // 0xf90
    CameraSnapshotState mSnapshotState;
};

/// Returns the camera actor the given accessor is attached to, if any.
Camera* getCamera(CameraAccessor* accessor);

/// Checks whether the given camera snapshot state is valid.
bool isCameraSnapshotValidMaybe(const CameraSnapshotState* state);

}  // namespace uking::act
