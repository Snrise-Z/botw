#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"

#include <prim/seadMemUtil.h>

namespace uking::action {

// NON_MATCHING: the compiler computes the address of the field at 0x119 after the zero-fill call
// instead of before it, so a different register holds it; the operations are the same.
CameraEventLookBase::CameraEventLookBase(const InitArg& arg) : CameraEvent(arg) {
    sead::MemUtil::fillZero(_84, sizeof(_84));
    _119 = 2;
    _11a = 2;
}

void CameraEventLookBase::initLookTarget() {}

void CameraEventLookBase::getLookTargetMtx(sead::Matrix34f*) {}

}  // namespace uking::action
