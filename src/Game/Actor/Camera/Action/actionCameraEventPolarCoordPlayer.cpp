#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"

namespace uking::action {

// NON_MATCHING: codegen only. The original merges the zero-initialisation of the target actor
// state arrays into a single memset that also covers the raw storage of the actor links before
// constructing them; this build zeroes each array with plain stores. The initialised values are
// identical.
CameraEventPolarCoordPlayer::CameraEventPolarCoordPlayer(const InitArg& arg)
    : CameraEventPolarCoord(arg) {}

}  // namespace uking::action
