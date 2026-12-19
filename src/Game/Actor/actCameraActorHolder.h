#pragma once

#include <heap/seadDisposer.h>

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

class Camera;

/// Holds the camera actors. Only the singleton machinery is modelled so far.
class CameraActorHolder {
    SEAD_SINGLETON_DISPOSER(CameraActorHolder)
public:
    virtual ~CameraActorHolder();

    static CameraActorHolder* getInstance();

    /// Returns the current camera actor, or null if there is none.
    Camera* getCameraActor();

    /// Acquires the current camera actor into @a accessor; does nothing if @a accessor is null.
    void acquireCameraActor(ksys::act::ActorLinkConstDataAccess& accessor);
};

/// Acquires the camera actor into @p accessor through the camera actor holder. Does nothing if
/// there is no camera actor. The original binary contains two identical out-of-line copies of this
/// function and of CameraActorHolder::acquireCameraActor(), one per translation unit that uses
/// them; this declaration models both.
void acquireCameraActor(ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
