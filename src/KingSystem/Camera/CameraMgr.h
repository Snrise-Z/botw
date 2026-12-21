#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVectorFwd.h>
#include "KingSystem/Camera/CameraS1.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class LookAtCamera;
class Viewport;
}  // namespace sead

namespace ksys {

class CameraMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(CameraMgr)
    CameraMgr() : mCameras{{0}, {1}} {}
    virtual ~CameraMgr();

public:
    bool init(const s32* ids);
    sead::LookAtCamera* getLookAtCamera() const;
    /// Returns the viewport used to project world positions onto the screen, or null if there is
    /// none. (0x7100d8c4c8, not decompiled yet; only its signature is known.)
    sead::Viewport* getViewport() const;

    // Names come from the function list; their purpose is not clear yet.
    void __auto0(s32 index, sead::LookAtCamera* camera);
    void __auto1(s32 index, sead::LookAtCamera* camera);
    void __auto2(s32 index);
    void __auto3(s32 index);
    /// Called from the game scene pre-calculation step. Empty in this build.
    void nullsub_3808();

private:
    CameraS1 mCameras[2];  // 0x28
};
KSYS_CHECK_SIZE_NX150(CameraMgr, 0x208);

}  // namespace ksys

namespace cam {

/// Returns whether the sphere at @a pos with the given @a radius is visible in the current camera's
/// frustum. The body (0x7100d8c658) has not been decompiled yet; only its signature is known.
bool isVisibleFromCamera(const sead::Vector3f& pos, f32 radius);

/// Returns whether @a pos is visible in the current look-at camera's frustum, ignoring anything
/// closer than @a near or farther than @a far.
/// The body (0x7100d8c538) has not been decompiled yet; only its signature is known.
bool isVisibleFromCameraWithinDistance(const sead::Vector3f& pos, f32 near, f32 far);

}  // namespace cam
