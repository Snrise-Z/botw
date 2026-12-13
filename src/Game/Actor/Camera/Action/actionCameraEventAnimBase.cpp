#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"

namespace uking::action {

CameraEventAnimBase::CameraEventAnimBase(const InitArg& arg)
    : CameraEvent(arg), mTargetActorMtx(sead::Matrix34f::ident) {}

}  // namespace uking::action
