#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"

#include <prim/seadMemUtil.h>

namespace uking::action {

// NON_MATCHING: the trailing fillZero call is tail-called instead of called followed by the
// epilogue; the result is identical.
CameraEventAnimBase::CameraEventAnimBase(const InitArg& arg)
    : CameraEvent(arg), mTargetActorMtx(sead::Matrix34f::ident), mState(0), _a0(nullptr),
      _a8(nullptr), _b0(nullptr), _b8(0) {
    sead::MemUtil::fillZero(_100, sizeof(_100));
}

}  // namespace uking::action
