#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

class Camera;

/// Holds a non-owning reference to the active camera actor.
class CameraActorHolder {
    SEAD_SINGLETON_DISPOSER(CameraActorHolder)
public:
    static CameraActorHolder* getInstance();

    /// Returns null when the current camera cannot safely be accessed.
    Camera* getCameraActorIfAccessSafe();
    Camera* getCameraActor();
    bool setCameraActor(Camera* camera);
    void clearCameraActorIfSame(Camera* camera);

    /// Acquires the current camera actor into @a accessor; does nothing if @a accessor is null.
    /// The original binary contains two identical out-of-line copies of this member function;
    /// this copy is the one the free acquireCameraActor() helper below calls, and the one
    /// uking::action::AreaRoot::calc_() and uking::ui::Manager::updateMenuStateAndCameraMode()
    /// call.
    void acquireCameraActor(ksys::act::ActorLinkConstDataAccess* accessor);

    /// Identical to acquireCameraActor(); the second copy of the member function, emitted by a
    /// different translation unit and only called by the free acquireCameraActorCopy() helper.
    void acquireCameraActorCopy(ksys::act::ActorLinkConstDataAccess* accessor);

private:
    CameraActorHolder() = default;

    Camera* mCamera = nullptr;
};
KSYS_CHECK_SIZE_NX150(CameraActorHolder, 0x28);

/// Acquires the camera actor into @p accessor through the camera actor holder. Does nothing if
/// there is no camera actor. The original binary contains two identical copies of this inline
/// helper; this one is called by uking::action::ForkASTrgRemainsHowl::calc_() and
/// updateCameraWaterRemainsData(), uking::ai::TowingPlayer::sendSandSealCameraMessages() and
/// uking::act::Player::updateModelOpacity().
void acquireCameraActor(ksys::act::ActorLinkConstDataAccess& accessor);

/// Identical to acquireCameraActor(); the second copy of the inline helper, emitted by a
/// different translation unit. It is called by uking::action::Msg2CameraReset::oneShot_(),
/// uking::action::Msg2CameraKeepState::oneShot_(),
/// uking::action::Msg2CameraResetNoConnect::oneShot_(), uking::act::Player::respawnAtRestartPos(),
/// uking::ui::ScreenAppCamera::onOpenStart() and
/// uking::ui::ScreenMainScreen::updateEnvironmentGauge().
void acquireCameraActorCopy(ksys::act::ActorLinkConstDataAccess& accessor);

/// Writes the current camera actor to @p out if it can be accessed safely. Does nothing if there
/// is no camera actor, it is not safe to access it, or @p out is null.
void getCameraActorIfAccessSafeOut(Camera** out);

}  // namespace uking::act
