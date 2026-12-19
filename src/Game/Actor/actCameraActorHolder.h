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

    /// Identical to acquireCameraActor(). The original binary contains a second out-of-line copy of
    /// the member function, emitted by the translation unit that also emitted the second copy of
    /// the free helper below.
    void acquireCameraActorForMsg2CameraActions(ksys::act::ActorLinkConstDataAccess& accessor);
};

/// Acquires the camera actor into @p accessor through the camera actor holder. Does nothing if
/// there is no camera actor.
void acquireCameraActor(ksys::act::ActorLinkConstDataAccess& accessor);

/// Identical to acquireCameraActor(). The original binary contains a second copy of this inline
/// helper, which the camera message actions (Msg2CameraReset, Msg2CameraKeepState) call.
void acquireCameraActorForMsg2CameraActions(ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
