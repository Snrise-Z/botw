#define CAMERA_EVENT_LOOK_BASE_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"

#include <prim/seadMemUtil.h>

namespace uking::action {

// NON_MATCHING: the compiler computes the address of the field at 0x119 after the zero-fill call
// instead of before it, so a different register holds it; the operations are the same.
CameraEventLookBase::CameraEventLookBase(const InitArg& arg) : CameraEvent(arg) {
    sead::MemUtil::fillZero(mLookState, sizeof(mLookState));
    mLatMode = 2;
    mReviseMode = 2;
}

CameraEventLookBase::~CameraEventLookBase() = default;

void CameraEventLookBase::initLookTarget() {}

void CameraEventLookBase::getLookTargetMtx(sead::Matrix34f*) {}

}  // namespace uking::action
