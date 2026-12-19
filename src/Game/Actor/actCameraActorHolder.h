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
    void acquireCameraActor_0(ksys::act::ActorLinkConstDataAccess& accessor);

    /// Acquires the current camera actor into @a accessor like acquireCameraActor_0().
    void acquireCameraActor(ksys::act::ActorLinkConstDataAccess& accessor);
};

/// Acquires the camera actor into @p accessor. Does nothing if there is no camera actor.
void acquireCameraActor_0(ksys::act::ActorLinkConstDataAccess& accessor);

/// Acquires the camera actor into @p accessor through the camera actor holder.
void acquireCameraActor(ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
