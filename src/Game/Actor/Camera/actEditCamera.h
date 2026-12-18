#pragma once

#include "Game/Actor/Camera/actCameraEditPackNames.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Camera;

/// An actor that lets the camera edit action override the camera packs used for each camera mode.
class EditCamera : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(EditCamera, ksys::act::Actor)
public:
    /// Writes the camera this actor overrides to @a out, if @a out is not null.
    void getCamera(Camera** out) const;
    // 0x840
    Camera* mCamera{};
    // 0x848
    CameraEditPackNames mDefaultPackNames{};
    // 0x880
    CameraEditPackNames mPackNames{};
};

}  // namespace uking::act
