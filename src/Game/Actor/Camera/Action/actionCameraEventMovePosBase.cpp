#include "Game/Actor/Camera/Action/actionCameraEventMovePosBase.h"

namespace uking::action {

CameraEventMovePosBase::CameraEventMovePosBase(const InitArg& arg) : CameraEvent(arg) {}

f32 CameraEventMovePosBase::getPatternFovy(const Pattern& pattern) const {
    return 0.0f;
}

bool CameraEventMovePosBase::isAccept1FrameDelay() const {
    return true;
}

}  // namespace uking::action
