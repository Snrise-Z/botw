#pragma once

#include <container/seadObjList.h>
#include <gfx/seadCamera.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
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
class ProjLookAtCamera : public sead::LookAtCamera, public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(ProjLookAtCamera, sead::LookAtCamera)
public:
    ProjLookAtCamera();
    ~ProjLookAtCamera() override;

    /// Sets the distance of the near clipping plane.
    void setNear(f32 near) { mNear = near; }

private:
    /// A registered camera entry. The type selects which CameraMgr slot list the entry belongs to.
    struct Entry {
        u32 mType;   // 0x00
        u32 mIndex;  // 0x04
    };

    u32 mFlags;  // 0x68 (bit 0 is toggled through a setter)
    f32 mNear;   // 0x6c
    f32 mFar;    // 0x70
    f32 mFovy;   // 0x74

    /// Offset applied to the projection, in clip space.
    sead::Vector2f mProjectionOffset;  // 0x78

    sead::ObjList<Entry> mEntries;  // 0x80
    /// Work buffer backing mEntries; must follow the list so that its free list can be set up.
    u8 mEntryBuffer[4 * 0x18];  // 0xac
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
