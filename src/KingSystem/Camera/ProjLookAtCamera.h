#pragma once

#include <gfx/seadCamera.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class PerspectiveProjection;
}  // namespace sead

namespace ksys::vlt {
class CameraMgrTask;
template <typename T>
class NodeMap;
}  // namespace ksys::vlt

namespace ksys {

/// The game's projection-based look-at camera.
///
/// The class has not been decompiled yet, so only the layout the decompiled callers need is
/// modelled here.
class ProjLookAtCamera : public sead::LookAtCamera, public sead::hostio::Node {
public:
    /// Sets the distance of the near clipping plane.
    void setNear(f32 near) { mNear = near; }

private:
    u32 mFlags;  // 0x68 (bit 0 is toggled through a setter)
    f32 mNear;   // 0x6c
    f32 mFar;    // 0x70
    f32 mFovy;   // 0x74

    /// The rest of the class layout has not been decompiled yet.
    u8 _78[0x98];
};
KSYS_CHECK_SIZE_NX150(ProjLookAtCamera, 0x110);

}  // namespace ksys

namespace cam {

/// Recomputes the view matrix of @a camera.
void updateMatrix(ksys::ProjLookAtCamera* camera);

/// Creates a camera named @a name and adds it to @a camera_map.
ksys::ProjLookAtCamera*
createDefaultCamera(ksys::vlt::NodeMap<ksys::vlt::CameraMgrTask>* camera_map,
                    const sead::SafeString& name, sead::Heap* heap);

/// Fills @a projection with the near/far/fovy/offset of @a camera and with the aspect ratio of
/// the projection of the camera that is currently selected.
/// (0x7100d8aed0, not decompiled yet; only its signature is known.)
void setupProjectionFromCamera(ksys::ProjLookAtCamera* camera,
                               sead::PerspectiveProjection* projection);

}  // namespace cam
