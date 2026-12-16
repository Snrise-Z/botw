#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowAbs.h"

namespace uking::action {

CameraEventAnimFlowAbs::CameraEventAnimFlowAbs(const InitArg& arg) : CameraEventAnimFlowBase(arg) {}

bool CameraEventAnimFlowAbs::isAbsolute() const {
    return true;
}

}  // namespace uking::action
