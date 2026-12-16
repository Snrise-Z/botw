#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Camera;

/// The camera pack names that are used for each camera mode of the camera edit actor.
struct CameraEditPackNames {
    // 0x00
    const char* normal;
    // 0x08
    const char* lockOn;
    // 0x10
    const char* wall;
    // 0x18
    const char* normalSubject;
    // 0x20
    const char* bow;
    // 0x28
    const char* bowSquat;
    // 0x30
    const char* bowLockOn;
};
KSYS_CHECK_SIZE_NX150(CameraEditPackNames, 0x38);

/// An actor that lets the camera edit action override the camera packs used for each camera mode.
class EditCamera : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(EditCamera, ksys::act::Actor)
public:
    // 0x840
    Camera* mCamera{};
    // 0x848
    CameraEditPackNames mDefaultPackNames{};
    // 0x880
    CameraEditPackNames mPackNames{};
};

}  // namespace uking::act
