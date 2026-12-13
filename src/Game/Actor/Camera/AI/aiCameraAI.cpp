#include "Game/Actor/Camera/AI/aiCameraAI.h"

namespace uking::ai {

CameraAI::CameraAI(const InitArg& arg)
    : ksys::act::ai::Ai(arg),
      uking::act::CameraAccessor(reinterpret_cast<ksys::act::ai::Action*>(this)) {}

bool CameraAI::init_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return initImpl_(heap);
}

void CameraAI::enter_(ksys::act::ai::InlineParamPack* params) {
    enterImpl_(params);
}

void CameraAI::calc_() {
    calcImpl_();
}

void CameraAI::leave_() {
    leaveImpl_();
}

void CameraAI::loadParams_() {
    loadParamsImpl_();
}

bool CameraAI::initImpl_(sead::Heap* heap) {
    return true;
}

void CameraAI::enterImpl_(ksys::act::ai::InlineParamPack* params) {}

void CameraAI::calcImpl_() {}

void CameraAI::leaveImpl_() {}

void CameraAI::loadParamsImpl_() {}

}  // namespace uking::ai
